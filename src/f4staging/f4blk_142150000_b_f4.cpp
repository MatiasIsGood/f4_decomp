// src/f4staging/f4blk_142150000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14215b0d0
namespace f4m_14215b0d0 {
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
namespace fl
{
class __multiple_inheritance XML;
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

extern "C" void (Instances::fl::XML::*DAT_14657dc70)(Value&, const Value&);

// src: PC_PDB_2019 0x14215b0d0
template<>
void ThunkFunc1<Instances::fl::XML, 1, Value const, Value const&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl::XML* instance = reinterpret_cast<Instances::fl::XML*>(obj.GetObject());
    Value def_ags;
    {
        Value temp_value = Value::GetUndefined();
        def_ags = temp_value;
    }
    const Value* argument = argc > 0 ? argv : &def_ags;
    auto invoke = [&]() {
        if (!vm.IsException())
            (instance->*DAT_14657dc70)(result, *argument);
    };
    invoke();
}
}
}
}
}   // namespace f4m_14215b0d0

// @f4 0x14215b370
namespace f4m_14215b370 {
// src: PC_PDB_2019 0x14215b370
// Scaleform AS3 thunk for Domain method 2 (one String argument, result written straight into the result value):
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
namespace fl
{
class __multiple_inheritance Domain;
}
}

typedef void (Instances::fl::Domain::*DomainMethod14215b370)(Value& result, const ASString& a0);
extern DomainMethod14215b370 DAT_14657e230;   // the thunk's method pointer (code, this adjustment)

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
struct UnboxArgV0<Value>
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
void ThunkFunc1<Instances::fl::Domain, 2, Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl::Domain* self = reinterpret_cast<Instances::fl::Domain*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657e230)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_14215b370

// @f4 0x14215b570
namespace f4m_14215b570 {
// src: PC_PDB_2019 0x14215b570
// Scaleform AS3 thunk for Array method 0 (a no-argument method returning an uint): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result (0 until set) and, unless the
// VM is handling an exception, boxes the value into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{
class __multiple_inheritance Array;
}
}

typedef void (Instances::fl::Array::*ArrayNumberMethod14215b570)(unsigned long& result);
extern ArrayNumberMethod14215b570 DAT_14657da80;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class Value
{
public:
    enum
    {
        kThisKind = 3,
        kKindMask = 0x1f
    };

    struct VU
    {
        unsigned long V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(unsigned long v)
    {
        SetKind(kThisKind);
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
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(0) {}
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

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl::Array, 0, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                      unsigned int argc, const Value* argv)
{
    Instances::fl::Array* obj = reinterpret_cast<Instances::fl::Array*>(_this.GetObject());
    UnboxArgV0<unsigned long> args(vm, result);
    (obj->*DAT_14657da80)(args.r);
}
}
}
}
}   // namespace f4m_14215b570

// @f4 0x14215b5e0
namespace f4m_14215b5e0 {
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
class __multiple_inheritance XML;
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

// The method that ThunkFunc0<XML, 2, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl::XML::*DAT_14657dc80)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 2 of XML on the this-object and stores the string it returns.  src: PC_PDB_2019 0x14215b5e0
template <>
void ThunkFunc0<Instances::fl::XML, 2, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl::XML* obj = static_cast<Instances::fl::XML*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657dc80)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215b5e0

// @f4 0x14215b650
namespace f4m_14215b650 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_14215b650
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

struct Machine_14215b650
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14215b650* heap;
};

struct ClassTraits_14215b650;
struct InstanceTraits_14215b650;
struct Class_14215b650;

extern const char DAT_142ebd760;
extern const char DAT_142ec0980;
extern const char DAT_142ec0900;
extern const char DAT_142ec09e0;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14215b650
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_14215b650(Machine_14215b650* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebd760);
        vtable = &DAT_142ec0980;
    }

    static void* operator new(size_t size, Heap_14215b650* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215b650*) {}
};

// Instance traits of this class.
struct InstanceTraits_14215b650
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_14215b650(Machine_14215b650* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebd760);
        vtable = &DAT_142ec0900;
    }

    static void* operator new(size_t size, Heap_14215b650* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215b650*) {}
};

// The class object itself.
struct Class_14215b650
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_14215b650(ClassTraits_14215b650* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ec09e0;
    }

    static void* operator new(size_t size, Heap_14215b650* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215b650*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14215b650
{
    ClassTraits_14215b650* pointer;

    explicit TraitsPointer_14215b650(ClassTraits_14215b650* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14215b650 FUN_14215b650(Machine_14215b650* machine)
{
    Heap_14215b650* heap = machine->heap;

    TraitsPointer_14215b650 classTraits(new (heap) ClassTraits_14215b650(machine));

    InstanceTraits_14215b650* instanceTraits = new (heap) InstanceTraits_14215b650(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_14215b650(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14215b650

// @f4 0x14215b740
namespace f4m_14215b740 {
// src: PC_PDB_2019 0x14215b740
// Scaleform AS3 thunk for Domain method 3 (one String argument, returns a Boolean):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer, and the returned value is boxed into the result value.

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

    struct VU
    {
        bool V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~0x1fu) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(1);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU value;
        Object* pObj;
    };
};

namespace Instances
{
namespace fl
{
class __multiple_inheritance Domain;
}
}

typedef void (Instances::fl::Domain::*DomainMethod14215b740)(bool& result, const ASString& a0);
extern DomainMethod14215b740 DAT_14657e240;   // the thunk's method pointer (code, this adjustment)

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

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(false) {}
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
void ThunkFunc1<Instances::fl::Domain, 3, bool, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl::Domain* self = reinterpret_cast<Instances::fl::Domain*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<bool, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657e240)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_14215b740

// @f4 0x14215b890
namespace f4m_14215b890 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
class Value;
namespace Instances {
namespace fl {
class GlobalObjectScript;
}
} // namespace Instances
class Object {};
namespace Instances {
namespace fl {
class GlobalObjectScript : public Object {};
} // namespace fl
} // namespace Instances
class VM {
public:
private:
  void ExecuteInternalUnsafe(const Value &, const Value &, Value &, unsigned,
                             const Value *, bool);

public:
  void ExecuteUnsafe(const Value &f, const Value &t, Value &v, unsigned n,
                     const Value *args) {
    ExecuteInternalUnsafe(f, t, v, n, args, false);
  }
  Instances::fl::GlobalObjectScript *GetGlobalObject() const;
};
extern void FUN_1420c6890(void *);

class Value {
public:
  unsigned Flags;
  void *Bonus;
  void *V1;
  void *V2;
  static const Value &GetUndefined();

  void Swap(Value &);

private:
  void AddRefWeakRef() const;
  void AddRefInternal() const;
  void ReleaseWeakRef();

public:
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

extern Value FUN_142065d50(Object *);
inline bool IsNullOrUndefined(const Value &v) {
  return v.kind() == 0 || v.IsNull();
}
void FUN_14215b890(const ThunkInfo &, VM &vm, const Value &function,
                   Value &result, unsigned argc, const Value *argv) {
  Value ret(Value::GetUndefined());
  if (argc < 1)
    vm.ExecuteUnsafe(function, FUN_142065d50(vm.GetGlobalObject()), ret, argc,
                     argv);
  else
    vm.ExecuteUnsafe(function,
                     IsNullOrUndefined(argv[0])
                         ? FUN_142065d50(vm.GetGlobalObject())
                         : argv[0],
                     ret, argc - 1, argv + 1);
  result.Swap(ret);
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215b890

// @f4 0x14215be20
namespace f4m_14215be20 {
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

namespace ClassTraits {
namespace fl {
class XMLList;
} // namespace fl
} // namespace ClassTraits

namespace InstanceTraits {
class CTraits : public InstanceTraits::Traits {
public:
    CTraits(VM& vm, const ClassInfo& ci);
};
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebcaa8;
extern void* DAT_142ec26c0[];
extern void* DAT_142ec2640[];
extern void* DAT_142ec2720[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl {
// The instance traits of XMLList.
class XMLList : public InstanceTraits::CTraits {
public:
    XMLList(VM& vm, const ClassInfo& ci) : CTraits(vm, ci)
    {
        traitsFlags |= 1;
        vtable = DAT_142ec2640;
        traitsType = 14;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl
} // namespace InstanceTraits

namespace Classes {
namespace fl {
// The class object of XMLList.
class XMLList : public Class {
public:
    XMLList(ClassTraits::Traits& traits) : Class(traits)
    {
        vtable = DAT_142ec2720;
    }
};
} // namespace fl
} // namespace Classes

namespace ClassTraits {
namespace fl {
// The class traits of XMLList.
class XMLList : public ClassTraits::Traits {
public:
    XMLList(VM& vm, const ClassInfo& ci) : Traits(vm, ci)
    {
        vtable = DAT_142ec26c0;
        traitsType = 14;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of XMLList.  src: PC_PDB_2019 0x14215be20
Pickable<Traits> XMLList::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) XMLList(vm, DAT_142ebcaa8));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::XMLList(vm, DAT_142ebcaa8));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::XMLList(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215be20

// @f4 0x14215bf80
namespace f4m_14215bf80 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_14215bf80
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

struct Machine_14215bf80
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14215bf80* heap;
};

struct ClassTraits_14215bf80;
struct InstanceTraits_14215bf80;
struct Class_14215bf80;

extern const char DAT_142ebdfa0;
extern const char DAT_142ec1000;
extern const char DAT_142ec0c10;
extern const char DAT_142ebe990;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14215bf80
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_14215bf80(Machine_14215bf80* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebdfa0);
        vtable = &DAT_142ec1000;
    }

    static void* operator new(size_t size, Heap_14215bf80* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215bf80*) {}
};

// Instance traits of this class.
struct InstanceTraits_14215bf80
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_14215bf80(Machine_14215bf80* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebdfa0);
        vtable = &DAT_142ec0c10;
    }

    static void* operator new(size_t size, Heap_14215bf80* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215bf80*) {}
};

// The class object itself.
struct Class_14215bf80
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_14215bf80(ClassTraits_14215bf80* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ebe990;
    }

    static void* operator new(size_t size, Heap_14215bf80* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215bf80*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14215bf80
{
    ClassTraits_14215bf80* pointer;

    explicit TraitsPointer_14215bf80(ClassTraits_14215bf80* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14215bf80 FUN_14215bf80(Machine_14215bf80* machine)
{
    Heap_14215bf80* heap = machine->heap;

    TraitsPointer_14215bf80 classTraits(new (heap) ClassTraits_14215bf80(machine));

    InstanceTraits_14215bf80* instanceTraits = new (heap) InstanceTraits_14215bf80(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_14215bf80(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14215bf80
