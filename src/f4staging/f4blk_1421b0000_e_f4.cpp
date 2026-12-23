// src/f4staging/f4blk_1421b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1421be140
namespace f4m_1421be140 {
// The script machine; only its pending-exception flag is used here.
struct Machine_1421be140
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_1421be140
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_1421be140
    {
        Payload_1421be140(bool flag) { asBool = flag; }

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
        payload = Payload_1421be140(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_1421be140 payload;
};

struct ThunkInfo_1421be140;

struct ObjectBase_1421be140
{
    void* unk00;
};

struct ObjectInterface_1421be140
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_1421be140 : ObjectBase_1421be140, ObjectInterface_1421be140
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_1421be140
{
    BoolResult_1421be140(Machine_1421be140& machine, Value_1421be140& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_1421be140()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_1421be140& machine;
    Value_1421be140& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_1421be140::* const DAT_14657e958)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_1421be140(const ThunkInfo_1421be140&, Machine_1421be140& machine, const Value_1421be140& object,
                   Value_1421be140& result, unsigned int, const Value_1421be140*)
{
    Object_1421be140* target = (Object_1421be140*)object.GetObject();
    BoolResult_1421be140 unboxed(machine, result);
    (target->*DAT_14657e958)(unboxed.value);
}
}   // namespace f4m_1421be140

// @f4 0x1421be380
namespace f4m_1421be380 {
struct ClassTraits_1421ba750;
struct InstanceTraits_1421ba750;
struct Machine_1421ba750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421be380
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

struct Machine_1421be380
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421be380* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421be380;
struct InstanceTraits_1421be380;

extern const char DAT_142ec5f00;
extern const char DAT_142ec7520;
void FUN_142216d90(ClassTraits_1421ba750*, Machine_1421ba750*, const void*);
InstanceTraits_1421ba750* FUN_142216df0(InstanceTraits_1421ba750*, Machine_1421ba750*, const void*);
void FUN_14205f840(Class_1421babd0*, ClassTraits_1421babd0*);
void FUN_1420cfe40(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421be380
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

    ClassTraits_1421be380(Machine_1421be380* machine)
    {
        FUN_142216d90(reinterpret_cast<ClassTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &DAT_142ec5f00);
        vtable = &DAT_142ec7520;
    }

    static void* operator new(size_t size, Heap_1421be380* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421be380*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421be380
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
struct Class_1421be380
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

    Class_1421be380(ClassTraits_1421be380* classTraits) { FUN_14205f840((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421be380* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421be380*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421be380
{
    ClassTraits_1421be380* pointer;

    explicit TraitsPointer_1421be380(ClassTraits_1421be380* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421be380 FUN_1421be380(Machine_1421be380* machine)
{
    Heap_1421be380* heap = machine->heap;

    TraitsPointer_1421be380 classTraits(new (heap) ClassTraits_1421be380(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421be380), 0);
    InstanceTraits_1421be380* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraits_1421be380*>(FUN_142216df0(reinterpret_cast<InstanceTraits_1421ba750*>((InstanceTraits_1421be380*)instanceMemory), reinterpret_cast<Machine_1421ba750*>(machine), &DAT_142ec5f00)) : 0;
    FUN_1420cfe40((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421be380(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421be380

// @f4 0x1421be460
namespace f4m_1421be460 {
struct ClassTraits_1421babd0;
struct Class_1421babd0;
struct InstanceTraits_1421babd0;
struct Machine_1421babd0;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421be460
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

struct Machine_1421be460
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421be460* heap;
};

struct ClassTraits_1421be460;
struct InstanceTraits_1421be460;
struct Class_1421be460;

extern const char DAT_142ec5b40;
extern const char DAT_142ec92c0;
extern const char DAT_142ec9240;
void FUN_142166e80(ClassTraits_1421babd0*, Machine_1421babd0*, const void*);
void FUN_142166ee0(InstanceTraits_1421babd0*, Machine_1421babd0*, const void*);
void FUN_14205f840(Class_1421babd0*, ClassTraits_1421babd0*);
void FUN_1420cfe40(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_1421be460
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_1421be460(Machine_1421be460* machine)
    {
        FUN_142166e80(reinterpret_cast<ClassTraits_1421babd0*>(this), reinterpret_cast<Machine_1421babd0*>(machine), &DAT_142ec5b40);
        vtable = &DAT_142ec92c0;
    }

    static void* operator new(size_t size, Heap_1421be460* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421be460*) {}
};

// Instance traits of this class.
struct InstanceTraits_1421be460
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_1421be460(Machine_1421be460* machine)
    {
        FUN_142166ee0(reinterpret_cast<InstanceTraits_1421babd0*>(this), reinterpret_cast<Machine_1421babd0*>(machine), &DAT_142ec5b40);
        vtable = &DAT_142ec9240;
    }

    static void* operator new(size_t size, Heap_1421be460* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421be460*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_1421be460
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_1421be460(ClassTraits_1421be460* classTraits) { FUN_14205f840(reinterpret_cast<Class_1421babd0*>(this), reinterpret_cast<ClassTraits_1421babd0*>(classTraits)); }

    static void* operator new(size_t size, Heap_1421be460* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421be460*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421be460
{
    ClassTraits_1421be460* pointer;

    explicit TraitsPointer_1421be460(ClassTraits_1421be460* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421be460 FUN_1421be460(Machine_1421be460* machine)
{
    Heap_1421be460* heap = machine->heap;

    TraitsPointer_1421be460 classTraits(new (heap) ClassTraits_1421be460(machine));

    InstanceTraits_1421be460* instanceTraits = new (heap) InstanceTraits_1421be460(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_1421babd0*>(classTraits.pointer), reinterpret_cast<InstanceTraits_1421babd0*>(instanceTraits));

    new (heap) Class_1421be460(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421be460

// @f4 0x1421be540
namespace f4m_1421be540 {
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

// The method that ThunkFunc0<URLRequest, 4, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::URLRequest::*DAT_14657e978)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 4 of URLRequest on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421be540
template <>
void ThunkFunc0<Instances::fl_net::URLRequest, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::URLRequest* obj = static_cast<Instances::fl_net::URLRequest*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657e978)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421be540

// @f4 0x1421be5d0
namespace f4m_1421be5d0 {
// src: PC_PDB_2019 0x1421be5d0
// Scaleform AS3 thunk for Socket method 19 (a no-argument method returning a Number): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result (+Infinity until set) and, unless the
// VM is handling an exception, boxes the number into the result value.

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
namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

typedef void (Instances::fl_net::Socket::*SocketNumberMethod1421be5d0)(double& result);
extern SocketNumberMethod1421be5d0 DAT_14657e798;   // the thunk's method pointer (code, this adjustment)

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
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }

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

struct ThunkInfo;

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl_net::Socket, 19, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                      unsigned int argc, const Value* argv)
{
    Instances::fl_net::Socket* obj = reinterpret_cast<Instances::fl_net::Socket*>(_this.GetObject());
    UnboxArgV0<double> args(vm, result);
    (obj->*DAT_14657e798)(args.r);
}
}
}
}
}   // namespace f4m_1421be5d0

// @f4 0x1421be640
namespace f4m_1421be640 {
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
                bool Convert2Boolean() const;
                void* GetObject() const { return value.VS.p1; }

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

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                ASString _0;
                ASString _1;
            };

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                T2 _2;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, bool& to)
            {
                to = v.Convert2Boolean();
            }

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r() {}
                ~UnboxArgV0();

                VM& vm;
                Value& Result;
                R r;
            };

            template <>
            struct UnboxArgV0<const Value>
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
                ~UnboxArgV1();

                ASString _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                ASString _1;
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

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<T0, T1, T2>& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                T2 _2;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* pObject;
            };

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

            }

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };


            template <typename T, int N, typename R, typename A0, typename A1, typename A2>
            struct ThunkFunc3
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl_net
                {
                    class SharedObject;
                }
            }

            namespace Classes
            {
                namespace fl_net
                {
                    // stand-in for the second base
                    class SharedObjectBase2
                    {
                    public:
                        void* unk00;
                    };

                    class SharedObject : public Class, public SharedObjectBase2
                    {
                    };
                }
            }
        }
    }
}

// SharedObject class method 0 (getLocal)
extern "C" const Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_net::SharedObject, 0, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>, const Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&, bool>::TMethod DAT_14657e648;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc3<Classes::fl_net::SharedObject, 0, SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool>::TMethod& ThunkFunc3<Classes::fl_net::SharedObject, 0, SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool>::GetMethod()
            {
                return DAT_14657e648;
            }

            // src: PC_PDB_2019 0x1421be640
            template <>
            void ThunkFunc3<Classes::fl_net::SharedObject, 0, SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Classes::fl_net::SharedObject* obj = static_cast<Classes::fl_net::SharedObject*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs3<const ASString&, const ASString&, bool> da(sm.CreateEmptyString(), sm.CreateConstString("null"), false);
                UnboxArgV3<SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.r, args._0, args._1, args._2);
            }
        }
    }
}
}   // namespace f4m_1421be640

// @f4 0x1421be7a0
namespace f4m_1421be7a0 {
// src: PC_PDB_2019 0x1421be7a0
// Scaleform AS3 thunk for URLRequest method 5 (one String argument, result written straight into the result value):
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

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod1421be7a0)(Value& result, const ASString& a0);
extern URLRequestMethod1421be7a0 DAT_14657e988;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc1<Instances::fl_net::URLRequest, 5, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::URLRequest* self = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657e988)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421be7a0

// @f4 0x1421be8a0
namespace f4m_1421be8a0 {
// src: PC_PDB_2019 0x1421be8a0
// Scaleform AS3 thunk for Socket method 20 (a no-argument method returning a Number): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result (+Infinity until set) and, unless the
// VM is handling an exception, boxes the number into the result value.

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
namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

typedef void (Instances::fl_net::Socket::*SocketNumberMethod1421be8a0)(double& result);
extern SocketNumberMethod1421be8a0 DAT_14657e7a8;   // the thunk's method pointer (code, this adjustment)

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
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }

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

struct ThunkInfo;

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl_net::Socket, 20, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                      unsigned int argc, const Value* argv)
{
    Instances::fl_net::Socket* obj = reinterpret_cast<Instances::fl_net::Socket*>(_this.GetObject());
    UnboxArgV0<double> args(vm, result);
    (obj->*DAT_14657e7a8)(args.r);
}
}
}
}
}   // namespace f4m_1421be8a0

// @f4 0x1421be9f0
namespace f4m_1421be9f0 {
extern "C" void FUN_1420c6890(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* node) : pNode(node) {
        pNode->AddRef();
    }

    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }

    ~ASString() {
        pNode->Release();
    }
};

class ASStringManager {
public:
    uint8_t pad00[0x40];
    ASStringNode EmptyStringNode;

    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    ASString CreateEmptyString() {
        return ASString(&EmptyStringNode);
    }

    ASString CreateConstString(const char* pstr, size_t length, unsigned long strFlags = 0) {
        return ASString(CreateConstStringNode(pstr, length, strFlags));
    }
};

namespace AS3 {

struct ThunkInfo;

class StringManager {
public:
    uint8_t pad00[0x208];
    ASStringManager* pStringManager;

    ASString CreateEmptyString() {
        return pStringManager->CreateEmptyString();
    }

    ASString CreateConstString(const char* pstr, size_t length, unsigned long strFlags = 0) {
        return pStringManager->CreateConstString(pstr, length, strFlags);
    }
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union {
        bool VBool;
        void* VObj;
        struct {
            uint64_t _1;
            uint64_t _2;
        } VS;
    } value;

    Value(bool v) : Flags(1), Bonus(0) {
        value.VBool = v;
    }

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus) {
        value.VS._1 = other.value.VS._1;
        value.VS._2 = other.value.VS._2;
        other.AddRef();
    }

    ~Value() {
        Release();
    }

    bool IsRefCounted() const {
        return static_cast<int>(Flags & 0x1F) > 9;
    }

    bool IsWeakRef() const {
        return ((Flags >> 9) & 1) != 0;
    }

    void AddRef() const {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    void* GetObject() const {
        return value.VObj;
    }

    bool Convert2Boolean() const;

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
};

class VM {
public:
    uint8_t pad00[0x10];
    StringManager& StringManagerRef;
    uint8_t pad18[0x90];
    bool HandleException;

    StringManager& GetStringManager() const {
        return StringManagerRef;
    }

    bool IsException() const {
        return HandleException;
    }
};

template <typename T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
}

namespace Classes {
namespace fl_net {
class SharedObjectBase1 {
public:
    uint8_t pad[8];
};
class SharedObjectBase2 {
public:
    uint8_t pad[8];
};
class SharedObject : public SharedObjectBase1, public SharedObjectBase2 {
};
}
}

template <typename A1>
struct DefArgs1 {
    ASString Arg1;
    DefArgs1(const ASString& a1) : Arg1(a1) {}
};

template <typename A1, typename A2>
struct DefArgs2 : public DefArgs1<A1> {
    ASString Arg2;
    DefArgs2(const ASString& a1, const ASString& a2) : DefArgs1<A1>(a1), Arg2(a2) {}
};

template <typename A1, typename A2, typename A3>
struct DefArgs3 : public DefArgs2<A1, A2> {
    Value Arg3;
    DefArgs3(const ASString& a1, const ASString& a2, const Value& a3)
        : DefArgs2<A1, A2>(a1, a2), Arg3(a3) {}
};

template <typename A1, typename A2, typename A3, typename A4>
struct DefArgs4 : public DefArgs3<A1, A2, A3> {
    bool Arg4;
    DefArgs4(const ASString& a1, const ASString& a2, const Value& a3, bool a4)
        : DefArgs3<A1, A2, A3>(a1, a2, a3), Arg4(a4) {}
};

template <typename R, typename A1>
struct UnboxArgV1 {
    uint8_t pad00[0x10];
    R Result;
    ASString Arg1;

    ~UnboxArgV1();
};

template <typename R, typename A1, typename A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    ASString Arg2;

    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<A1, A2>& da);
};

template <typename R, typename A1, typename A2, typename A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    const Value* Arg3;

    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<A1, A2, A3>& da)
        : UnboxArgV2<R, A1, A2>(vm, result, argc, argv, da)
        , Arg3(argc > 2 ? &argv[2] : &da.Arg3) {}
};

template <typename R, typename A1, typename A2, typename A3, typename A4>
struct UnboxArgV4 : public UnboxArgV3<R, A1, A2, A3> {
    bool Arg4;

    UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs4<A1, A2, A3, A4>& da)
        : UnboxArgV3<R, A1, A2, A3>(vm, result, argc, argv, da)
        , Arg4(da.Arg4) {
        if (!vm.IsException() && argc > 3) {
            Arg4 = argv[3].Convert2Boolean();
        }
    }
};

template <typename T, int N, typename R, typename A1, typename A2, typename A3, typename A4>
struct ThunkFunc4 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}
}
}

extern void (Scaleform::GFx::AS3::Classes::fl_net::SharedObject::*DAT_14657e658)(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>&,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::AS3::Value&,
    bool);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x1421be9f0
template <>
void ThunkFunc4<
    Classes::fl_net::SharedObject,
    1,
    SPtr<Instances::fl_net::SharedObject>,
    const ASString&,
    const ASString&,
    const Value&,
    bool>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    Classes::fl_net::SharedObject* _this = static_cast<Classes::fl_net::SharedObject*>(obj.GetObject());
    StringManager& sm = vm.GetStringManager();
    DefArgs4<const ASString&, const ASString&, const Value&, bool> def_ags(
        sm.CreateEmptyString(),
        sm.CreateConstString("null", 4),
        Value(false),
        false);
    UnboxArgV4<SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, const Value&, bool> args(
        vm, result, argc, argv, def_ags);
    if (!vm.IsException()) {
        (_this->*DAT_14657e658)(
            args.Result, args.Arg1, args.Arg2, *args.Arg3, args.Arg4);
    }
}

}
}
}
}   // namespace f4m_1421be9f0

// @f4 0x1421bec80
namespace f4m_1421bec80 {
struct Machine_1421babd0;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bec80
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

struct Machine_1421bec80
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bec80* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421bec80;
struct InstanceTraits_1421bec80;

extern const char DAT_142ec64a0;
extern const char DAT_142ec7580;
void FUN_142166e80(ClassTraits_1421babd0*, Machine_1421babd0*, const void*);
InstanceTraits_1421bec80* FUN_142166960(InstanceTraits_1421bec80* self, Machine_1421bec80* machine, const void* classInfo);
void FUN_14205f840(Class_1421babd0*, ClassTraits_1421babd0*);
void FUN_1420cfe40(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421bec80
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

    ClassTraits_1421bec80(Machine_1421bec80* machine)
    {
        FUN_142166e80(reinterpret_cast<ClassTraits_1421babd0*>(this), reinterpret_cast<Machine_1421babd0*>(machine), &DAT_142ec64a0);
        vtable = &DAT_142ec7580;
    }

    static void* operator new(size_t size, Heap_1421bec80* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bec80*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421bec80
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
struct Class_1421bec80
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

    Class_1421bec80(ClassTraits_1421bec80* classTraits) { FUN_14205f840((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421bec80* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bec80*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bec80
{
    ClassTraits_1421bec80* pointer;

    explicit TraitsPointer_1421bec80(ClassTraits_1421bec80* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bec80 FUN_1421bec80(Machine_1421bec80* machine)
{
    Heap_1421bec80* heap = machine->heap;

    TraitsPointer_1421bec80 classTraits(new (heap) ClassTraits_1421bec80(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421bec80), 0);
    InstanceTraits_1421bec80* instanceTraits = instanceMemory ? FUN_142166960((InstanceTraits_1421bec80*)instanceMemory, machine, &DAT_142ec64a0) : 0;
    FUN_1420cfe40((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421bec80(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bec80

// @f4 0x1421bed60
namespace f4m_1421bed60 {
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
class __multiple_inheritance URLRequest;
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

extern "C" void (Instances::fl_net::URLRequest::*DAT_14657e9a8)(Value&, const Value&);

// src: PC_PDB_2019 0x1421bed60
template<>
void ThunkFunc1<Instances::fl_net::URLRequest, 7, Value const, Value const&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_net::URLRequest* instance = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    Value def_ags;
    {
        Value temp_value = Value::GetUndefined();
        def_ags = temp_value;
    }
    const Value* argument = argc > 0 ? argv : &def_ags;
    auto invoke = [&]() {
        if (!vm.IsException())
            (instance->*DAT_14657e9a8)(result, *argument);
    };
    invoke();
}
}
}
}
}   // namespace f4m_1421bed60

// @f4 0x1421beea0
namespace f4m_1421beea0 {
struct ASStringNode_1421beea0;
struct ASString_1421beea0;
struct Value_1421beea0;
struct CheckResult_1421beea0 { bool result; };

extern void FUN_1421aca00(ASStringNode_1421beea0* node);
extern CheckResult_1421beea0* FUN_142088350(const Value_1421beea0* val, CheckResult_1421beea0* cr, uint32_t& out);
extern CheckResult_1421beea0* FUN_142087920(const Value_1421beea0* val, CheckResult_1421beea0* cr, ASString_1421beea0& out);
extern void FUN_142081480(Value_1421beea0* val, const ASString_1421beea0& s);

struct ASStringManager_1421beea0;
struct ASStringNode_1421beea0 {
    uint64_t unk00;
    ASStringManager_1421beea0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_1421beea0 {
    uint8_t unk00[0x40];
    ASStringNode_1421beea0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_1421beea0 nullNode;
};

struct ASString_1421beea0 {
    ASStringNode_1421beea0* pNode;

    __forceinline ASString_1421beea0(ASStringNode_1421beea0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_1421beea0(ASStringNode_1421beea0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_1421beea0(const ASString_1421beea0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_1421beea0() {
        ASStringNode_1421beea0* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_1421beea0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_1421beea0* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct VU_1421beea0 {
    union {
        void* p1;
        struct { void* a; void* b; } vptr;
    };
};

struct Value_1421beea0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1421beea0 value;
};

struct StringMgrHolder_1421beea0 {
    uint8_t unk00[0x208];
    ASStringManager_1421beea0* stringMgr;
};

struct VM_1421beea0 {
    uint8_t unk00[0x10];
    StringMgrHolder_1421beea0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_1421beea0 { uint64_t a; };
struct BaseB_1421beea0 { uint64_t b; };
struct Target_1421beea0 : BaseA_1421beea0, BaseB_1421beea0 {};

typedef void (Target_1421beea0::*MethodPtr_1421beea0)(ASString_1421beea0&, uint32_t, const ASString_1421beea0&);
extern MethodPtr_1421beea0 DAT_14657e7c8;

struct UnboxBase_1421beea0 {
    VM_1421beea0* vm;
    Value_1421beea0* result;
    ASString_1421beea0 r;

    __forceinline UnboxBase_1421beea0(VM_1421beea0& v, Value_1421beea0& res)
        : vm(&v), result(&res), r(&vm->strHolder->stringMgr->emptyNode, 0) {}
    __forceinline ~UnboxBase_1421beea0() {
        if (!vm->handleException) {
            FUN_142081480(result, r);
        }
    }
};

struct UnboxArgV1_1421beea0 : UnboxBase_1421beea0 {
    uint32_t a1;

    __forceinline UnboxArgV1_1421beea0(VM_1421beea0& v, Value_1421beea0& res, uint32_t argc, const Value_1421beea0* argv, uint32_t d1)
        : UnboxBase_1421beea0(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_1421beea0 cr;
            FUN_142088350(&argv[0], &cr, a1);
        }
    }
};

struct UnboxArgV2_1421beea0 : UnboxArgV1_1421beea0 {
    ASString_1421beea0 a2;

    __forceinline UnboxArgV2_1421beea0(VM_1421beea0& v, Value_1421beea0& res, uint32_t argc, const Value_1421beea0* argv, uint32_t d1, const ASString_1421beea0& d2)
        : UnboxArgV1_1421beea0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            uint32_t kind = argv[1].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[1].value.p1 == 0) {
                a2.SetNull();
            } else {
                CheckResult_1421beea0 cr;
                FUN_142087920(&argv[1], &cr, a2);
            }
        }
    }
};

struct ThunkInfo_1421beea0 {};
struct ThunkFunc2_1421beea0 {
    static void FUN_1421beea0(const ThunkInfo_1421beea0& ti, VM_1421beea0& vm, const Value_1421beea0& _this, Value_1421beea0& result, uint32_t argc, const Value_1421beea0* argv);
};

// src: PC_PDB_2019 0x1421beea0
void ThunkFunc2_1421beea0::FUN_1421beea0(const ThunkInfo_1421beea0& ti, VM_1421beea0& vm, const Value_1421beea0& _this, Value_1421beea0& result, uint32_t argc, const Value_1421beea0* argv) {
    Target_1421beea0* obj = (Target_1421beea0*)_this.value.p1;
    ASString_1421beea0 def2(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2_1421beea0 args(vm, result, argc, argv, 0u, def2);
    if (!vm.handleException) {
        (obj->*DAT_14657e7c8)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_1421beea0
