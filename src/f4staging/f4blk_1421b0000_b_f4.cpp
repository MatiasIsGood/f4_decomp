// src/f4staging/f4blk_1421b0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421bb070
namespace f4m_1421bb070 {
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
class __multiple_inheritance URLVariables;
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

// The method that ThunkFunc0<URLVariables, 1, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::URLVariables::*DAT_14657eac8)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 1 of URLVariables on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bb070
template <>
void ThunkFunc0<Instances::fl_net::URLVariables, 1, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::URLVariables* obj = static_cast<Instances::fl_net::URLVariables*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657eac8)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bb070

// @f4 0x1421bb0e0
namespace f4m_1421bb0e0 {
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

// The method that ThunkFunc0<URLRequest, 18, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::URLRequest::*DAT_14657ea58)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 18 of URLRequest on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bb0e0
template <>
void ThunkFunc0<Instances::fl_net::URLRequest, 18, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::URLRequest* obj = static_cast<Instances::fl_net::URLRequest*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657ea58)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bb0e0

// @f4 0x1421bb1e0
namespace f4m_1421bb1e0 {
struct ASStringNode_1421bb1e0;
extern void FUN_1421aca00(ASStringNode_1421bb1e0* node);
struct CheckResult_1421bb1e0 { bool result; };
struct Value_1421bb1e0;
struct VM_1421bb1e0;
struct ASString_1421bb1e0;
extern CheckResult_1421bb1e0* FUN_142087060(const Value_1421bb1e0* val, CheckResult_1421bb1e0* cr, int32_t& out);
extern bool FUN_142086f10(const Value_1421bb1e0* val);
extern CheckResult_1421bb1e0* FUN_142087920(const Value_1421bb1e0* val, CheckResult_1421bb1e0* cr, ASString_1421bb1e0& out);
extern const Value_1421bb1e0& FUN_1420ae1d0();
extern void FUN_14207db50(const Value_1421bb1e0* v);
extern void FUN_14207dae0(const Value_1421bb1e0* v);
extern void FUN_1420c6b30(Value_1421bb1e0* val);
extern void FUN_1420c6890(Value_1421bb1e0* val);

struct ASStringManager_1421bb1e0;
struct ASStringNode_1421bb1e0 {
    uint64_t unk00;
    ASStringManager_1421bb1e0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_1421bb1e0 {
    uint8_t unk00[0x40];
    ASStringNode_1421bb1e0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_1421bb1e0 nullNode;
};

struct ASString_1421bb1e0 {
    ASStringNode_1421bb1e0* pNode;

    __forceinline ASString_1421bb1e0(ASStringNode_1421bb1e0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_1421bb1e0(ASStringNode_1421bb1e0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_1421bb1e0(const ASString_1421bb1e0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_1421bb1e0() {
        ASStringNode_1421bb1e0* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_1421bb1e0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_1421bb1e0* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct VU_1421bb1e0 {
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
    __forceinline VU_1421bb1e0() {}
};

struct Value_1421bb1e0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1421bb1e0 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_1421bb1e0(const Value_1421bb1e0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                FUN_14207db50(&o);
            } else {
                FUN_14207dae0(&o);
            }
        }
    }
    __forceinline ~Value_1421bb1e0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct StringMgrHolder_1421bb1e0 {
    uint8_t unk00[0x208];
    ASStringManager_1421bb1e0* stringMgr;
};
struct VM_1421bb1e0 {
    uint8_t unk00[0x10];
    StringMgrHolder_1421bb1e0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs1_1421bb1e0 {
    ASString_1421bb1e0 d1;
    __forceinline DefArgs1_1421bb1e0(const ASString_1421bb1e0& p1) : d1(p1) {}
};
struct DefArgs2_1421bb1e0 : DefArgs1_1421bb1e0 {
    Value_1421bb1e0 d2;
    __forceinline DefArgs2_1421bb1e0(const ASString_1421bb1e0& p1, const Value_1421bb1e0& p2) : DefArgs1_1421bb1e0(p1), d2(p2) {}
};
struct DefArgs3_1421bb1e0 : DefArgs2_1421bb1e0 {
    bool d3;
    __forceinline DefArgs3_1421bb1e0(const ASString_1421bb1e0& p1, const Value_1421bb1e0& p2, bool p3) : DefArgs2_1421bb1e0(p1, p2), d3(p3) {}
};
struct DefArgs4_1421bb1e0 : DefArgs3_1421bb1e0 {
    int32_t d4;
    __forceinline DefArgs4_1421bb1e0(const ASString_1421bb1e0& p1, const Value_1421bb1e0& p2, bool p3, int32_t p4) : DefArgs3_1421bb1e0(p1, p2, p3), d4(p4) {}
};
struct DefArgs5_1421bb1e0 : DefArgs4_1421bb1e0 {
    bool d5;
    __forceinline DefArgs5_1421bb1e0(const ASString_1421bb1e0& p1, const Value_1421bb1e0& p2, bool p3, int32_t p4, bool p5) : DefArgs4_1421bb1e0(p1, p2, p3, p4), d5(p5) {}
};
typedef DefArgs5_1421bb1e0 DefArgs_1421bb1e0;

struct BaseA_1421bb1e0 { uint64_t a; };
struct BaseB_1421bb1e0 { uint64_t b; };
struct Target_1421bb1e0 : BaseA_1421bb1e0, BaseB_1421bb1e0 {};

typedef void (Target_1421bb1e0::*MethodPtr_1421bb1e0)(Value_1421bb1e0&, const ASString_1421bb1e0&, const Value_1421bb1e0&, bool, int32_t, bool);
extern MethodPtr_1421bb1e0 DAT_14657e908;

struct UnboxBase_1421bb1e0 {
    VM_1421bb1e0* vm;
    Value_1421bb1e0* result;
    __forceinline UnboxBase_1421bb1e0(VM_1421bb1e0& v, Value_1421bb1e0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_1421bb1e0 : UnboxBase_1421bb1e0 {
    ASString_1421bb1e0 a1;

    __forceinline UnboxArgV1_1421bb1e0(VM_1421bb1e0& v, Value_1421bb1e0& res, uint32_t argc, const Value_1421bb1e0* argv, const DefArgs_1421bb1e0& defs)
        : UnboxBase_1421bb1e0(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_1421bb1e0 cr;
                FUN_142087920(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_1421bb1e0 : UnboxArgV1_1421bb1e0 {
    const Value_1421bb1e0* a2;

    __forceinline UnboxArgV2_1421bb1e0(VM_1421bb1e0& v, Value_1421bb1e0& res, uint32_t argc, const Value_1421bb1e0* argv, const DefArgs_1421bb1e0& defs)
        : UnboxArgV1_1421bb1e0(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3_1421bb1e0 : UnboxArgV2_1421bb1e0 {
    bool a3;

    __forceinline UnboxArgV3_1421bb1e0(VM_1421bb1e0& v, Value_1421bb1e0& res, uint32_t argc, const Value_1421bb1e0* argv, const DefArgs_1421bb1e0& defs)
        : UnboxArgV2_1421bb1e0(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = FUN_142086f10(&argv[2]);
        }
    }
};
struct UnboxArgV4_1421bb1e0 : UnboxArgV3_1421bb1e0 {
    int32_t a4;

    __forceinline UnboxArgV4_1421bb1e0(VM_1421bb1e0& v, Value_1421bb1e0& res, uint32_t argc, const Value_1421bb1e0* argv, const DefArgs_1421bb1e0& defs)
        : UnboxArgV3_1421bb1e0(v, res, argc, argv, defs), a4(defs.d4) {
        if (!v.handleException && argc > 3) {
            CheckResult_1421bb1e0 cr; FUN_142087060(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5_1421bb1e0 : UnboxArgV4_1421bb1e0 {
    bool a5;

    __forceinline UnboxArgV5_1421bb1e0(VM_1421bb1e0& v, Value_1421bb1e0& res, uint32_t argc, const Value_1421bb1e0* argv, const DefArgs_1421bb1e0& defs)
        : UnboxArgV4_1421bb1e0(v, res, argc, argv, defs), a5(defs.d5) {
        if (!v.handleException && argc > 4) {
            a5 = FUN_142086f10(&argv[4]);
        }
    }
};

struct ThunkInfo_1421bb1e0 {};

struct ThunkFunc5_1421bb1e0 {
    static void FUN_1421bb1e0(const ThunkInfo_1421bb1e0& ti, VM_1421bb1e0& vm, const Value_1421bb1e0& _this, Value_1421bb1e0& result, uint32_t argc, const Value_1421bb1e0* argv);
};

// src: PC_PDB_2019 0x1421bb1e0
void ThunkFunc5_1421bb1e0::FUN_1421bb1e0(const ThunkInfo_1421bb1e0& ti, VM_1421bb1e0& vm, const Value_1421bb1e0& _this, Value_1421bb1e0& result, uint32_t argc, const Value_1421bb1e0* argv) {
    Target_1421bb1e0* obj = (Target_1421bb1e0*)_this.value.vptr.p1;
    StringMgrHolder_1421bb1e0& sm = *vm.strHolder;
    DefArgs_1421bb1e0 defs(ASString_1421bb1e0(&sm.stringMgr->emptyNode, 0), Value_1421bb1e0(FUN_1420ae1d0()), false, 0, false);
    UnboxArgV5_1421bb1e0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*DAT_14657e908)(*args.result, args.a1, *args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace f4m_1421bb1e0

// @f4 0x1421bb480
namespace f4m_1421bb480 {
// src: PC_PDB_2019 0x1421bb480
// Scaleform AS3 thunk for URLRequest method 19 (one String argument, result written straight into the result value):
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

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod1421bb480)(Value& result, const ASString& a0);
extern URLRequestMethod1421bb480 DAT_14657ea68;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc1<Instances::fl_net::URLRequest, 19, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::URLRequest* self = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657ea68)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bb480

// @f4 0x1421bb630
namespace f4m_1421bb630 {
// The script machine; only its pending-exception flag is used here.
struct Machine_1421bb630
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_1421bb630
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_1421bb630
    {
        Payload_1421bb630(bool flag) { asBool = flag; }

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
        payload = Payload_1421bb630(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_1421bb630 payload;
};

struct ThunkInfo_1421bb630;

struct ObjectBase_1421bb630
{
    void* unk00;
};

struct ObjectInterface_1421bb630
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_1421bb630 : ObjectBase_1421bb630, ObjectInterface_1421bb630
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_1421bb630
{
    BoolResult_1421bb630(Machine_1421bb630& machine, Value_1421bb630& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_1421bb630()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_1421bb630& machine;
    Value_1421bb630& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_1421bb630::* const DAT_14657ea78)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_1421bb630(const ThunkInfo_1421bb630&, Machine_1421bb630& machine, const Value_1421bb630& object,
                   Value_1421bb630& result, unsigned int, const Value_1421bb630*)
{
    Object_1421bb630* target = (Object_1421bb630*)object.GetObject();
    BoolResult_1421bb630 unboxed(machine, result);
    (target->*DAT_14657ea78)(unboxed.value);
}
}   // namespace f4m_1421bb630

// @f4 0x1421bb710
namespace f4m_1421bb710 {
// src: PC_PDB_2019 0x1421bb710
// Scaleform AS3 thunk for URLLoader method 2 (one URLRequest argument, result written straight into the result value):
// coerces the argument to a URLRequest (null when missing), then, unless the VM is handling an exception, calls the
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
class __multiple_inheritance URLLoader;
}
}
namespace Instances
{
namespace fl_net
{
class URLRequest;
}
}

extern const TypeInfo DAT_142ec5628;   // the URLRequest class's type info

typedef void (Instances::fl_net::URLLoader::*URLLoaderMethod1421bb710)(const Value& result,
                                                             Instances::fl_net::URLRequest* a0);
extern URLLoaderMethod1421bb710 DAT_14657e928;   // the thunk's method pointer (code, this adjustment)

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
            ReadArgObject(avm, DAT_142ec5628, argv[0], a0);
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
void ThunkFunc1<Instances::fl_net::URLLoader, 2, const Value, Instances::fl_net::URLRequest*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_net::URLLoader* self = reinterpret_cast<Instances::fl_net::URLLoader*>(obj.GetObject());
    UnboxArgV1<const Value, Instances::fl_net::URLRequest*> args(
        vm, result, argc, argv, DefArgs1<Instances::fl_net::URLRequest*>(0));
    if (!vm.IsException())
        (self->*DAT_14657e928)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bb710

// @f4 0x1421bb940
namespace f4m_1421bb940 {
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

// The method that ThunkFunc0<URLRequest, 22, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::URLRequest::*DAT_14657ea98)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 22 of URLRequest on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bb940
template <>
void ThunkFunc0<Instances::fl_net::URLRequest, 22, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::URLRequest* obj = static_cast<Instances::fl_net::URLRequest*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657ea98)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bb940

// @f4 0x1421bb9b0
namespace f4m_1421bb9b0 {
// src: PC_PDB_2019 0x1421bb9b0
// Scaleform AS3 thunk for SharedObject method 0 (a no-argument method returning a Object): unboxes the receiver, calls the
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
struct SharedObjectLink1421bb9b0
{
};

class SharedObject : public Object, public SharedObjectLink1421bb9b0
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

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod1421bb9b0)(SPtr<Instances::fl::Object>& result);
extern SharedObjectMethod1421bb9b0 DAT_14657e558;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl_net::SharedObject, 0, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Instances::fl_net::SharedObject* obj = reinterpret_cast<Instances::fl_net::SharedObject*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::Object> > args(vm, result);
    (obj->*DAT_14657e558)(args.r);
}
}
}
}
}   // namespace f4m_1421bb9b0

// @f4 0x1421bba60
namespace f4m_1421bba60 {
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
class __multiple_inheritance Socket;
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

extern "C" void (Instances::fl_net::Socket::*DAT_14657e8b8)(Value&, const Value&);

// src: PC_PDB_2019 0x1421bba60
template<>
void ThunkFunc1<Instances::fl_net::Socket, 37, Value const, Value const&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    Value def_ags;
    {
        Value temp_value = Value::GetUndefined();
        def_ags = temp_value;
    }
    const Value* argument = argc > 0 ? argv : &def_ags;
    auto invoke = [&]() {
        if (!vm.IsException())
            (instance->*DAT_14657e8b8)(result, *argument);
    };
    invoke();
}
}
}
}
}   // namespace f4m_1421bba60

// @f4 0x1421bbba0
namespace f4m_1421bbba0 {
// src: PC_PDB_2019 0x1421bbba0
// Scaleform AS3 thunk for URLRequest method 23 (one String argument, result written straight into the result value):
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

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod1421bbba0)(Value& result, const ASString& a0);
extern URLRequestMethod1421bbba0 DAT_14657eaa8;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc1<Instances::fl_net::URLRequest, 23, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::URLRequest* self = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657eaa8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bbba0

// @f4 0x1421bbca0
namespace f4m_1421bbca0 {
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
class __multiple_inheritance SharedObject;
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

extern "C" void (Instances::fl_net::SharedObject::*DAT_14657e568)(Value&, const Value&);

// src: PC_PDB_2019 0x1421bbca0
template<>
void ThunkFunc1<Instances::fl_net::SharedObject, 1, Value const, Value const&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_net::SharedObject* instance = reinterpret_cast<Instances::fl_net::SharedObject*>(obj.GetObject());
    Value def_ags;
    {
        Value temp_value = Value::GetUndefined();
        def_ags = temp_value;
    }
    const Value* argument = argc > 0 ? argv : &def_ags;
    auto invoke = [&]() {
        if (!vm.IsException())
            (instance->*DAT_14657e568)(result, *argument);
    };
    invoke();
}
}
}
}
}   // namespace f4m_1421bbca0

// @f4 0x1421bbe50
namespace f4m_1421bbe50 {
// src: PC_PDB_2019 0x1421bbe50
// Scaleform AS3 thunk for SharedObject method 2 (a no-argument method returning a Object): unboxes the receiver, calls the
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
struct SharedObjectLink1421bbe50
{
};

class SharedObject : public Object, public SharedObjectLink1421bbe50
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

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod1421bbe50)(SPtr<Instances::fl::Object>& result);
extern SharedObjectMethod1421bbe50 DAT_14657e578;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl_net::SharedObject, 2, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Instances::fl_net::SharedObject* obj = reinterpret_cast<Instances::fl_net::SharedObject*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::Object> > args(vm, result);
    (obj->*DAT_14657e578)(args.r);
}
}
}
}
}   // namespace f4m_1421bbe50

// @f4 0x1421bbfe0
namespace f4m_1421bbfe0 {
// src: PC_PDB_2019 0x1421bbfe0
// Scaleform AS3 thunk for Socket method 40 (one String argument, result written straight into the result value):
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

typedef void (Instances::fl_net::Socket::*SocketMethod1421bbfe0)(Value& result, const ASString& a0);
extern SocketMethod1421bbfe0 DAT_14657e8e8;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc1<Instances::fl_net::Socket, 40, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657e8e8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bbfe0
