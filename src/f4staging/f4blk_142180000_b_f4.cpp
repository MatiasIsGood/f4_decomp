// src/f4staging/f4blk_142180000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14218b5f0
namespace f4m_14218b5f0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[8];
    uint8_t* pManager;
    uint8_t unk10[8];
    uint32_t RefCount;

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

    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
    void AssignUnsafe(const ASString& v);
};

struct StringManager_14218b5f0 {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};

struct VMInner_14218b5f0 {
    uint8_t unk00[0x208];
    StringManager_14218b5f0* StringMgr;
};

class VM {
public:
    uint8_t unk00[0x10];
    VMInner_14218b5f0* Inner;
    uint8_t unk18[0x90];
    bool ExceptionThrown;
};

struct ThunkInfo {};

namespace Instances {
namespace fl {
class GlobalObjectCPP;
}
}

template <class C, unsigned int Idx, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

struct MemberFnPtr_14218b5f0 {
    void (*fn)(void*, Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14218b5f0 DAT_14657e260;

struct ASStringEmpty_14218b5f0 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14218b5f0(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14218b5f0() { pNode->Release(); }
};

struct BoxArgRetStr_14218b5f0 {
    Scaleform::GFx::AS3::VM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString r;

    BoxArgRetStr_14218b5f0(Scaleform::GFx::AS3::VM& v, Scaleform::GFx::AS3::Value& res)
        : vm(&v), result(&res), r(&vm->Inner->StringMgr->EmptyNode) {}
    ~BoxArgRetStr_14218b5f0() {
        if (!vm->ExceptionThrown) {
            result->AssignUnsafe(r);
        }
    }
};

struct UnboxArgStr_14218b5f0 : BoxArgRetStr_14218b5f0 {
    Scaleform::GFx::ASString a1;

    UnboxArgStr_14218b5f0(
        Scaleform::GFx::AS3::VM& v,
        Scaleform::GFx::AS3::Value& res,
        const Scaleform::GFx::ASString& def,
        unsigned int argc,
        const Scaleform::GFx::AS3::Value* argv)
        : BoxArgRetStr_14218b5f0(v, res), a1(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1fU;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(a1.pNode->pManager + 0x68);
                a1.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14218b5f0
template <>
void ThunkFunc1<Instances::fl::GlobalObjectCPP, 46, ASString, const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    void* pObj = reinterpret_cast<void*>(obj.ValLo);
    ASStringEmpty_14218b5f0 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArgStr_14218b5f0 args(vm, result, *reinterpret_cast<const ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(pObj) + DAT_14657e260.adj;
        DAT_14657e260.fn(self, args.r, args.a1);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14218b5f0

// @f4 0x14218b740
namespace f4m_14218b740 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[8];
    uint8_t* pManager;
    uint8_t unk10[8];
    uint32_t RefCount;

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

    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
    void AssignUnsafe(const ASString& v);
};

struct StringManager_14218b740 {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};

struct VMInner_14218b740 {
    uint8_t unk00[0x208];
    StringManager_14218b740* StringMgr;
};

class VM {
public:
    uint8_t unk00[0x10];
    VMInner_14218b740* Inner;
    uint8_t unk18[0x90];
    bool ExceptionThrown;
};

struct ThunkInfo {};

namespace Instances {
namespace fl {
class GlobalObjectCPP;
}
}

template <class C, unsigned int Idx, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

struct MemberFnPtr_14218b740 {
    void (*fn)(void*, Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14218b740 DAT_14657e270;

struct ASStringEmpty_14218b740 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14218b740(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14218b740() { pNode->Release(); }
};

struct BoxArgRetStr_14218b740 {
    Scaleform::GFx::AS3::VM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString r;

    BoxArgRetStr_14218b740(Scaleform::GFx::AS3::VM& v, Scaleform::GFx::AS3::Value& res)
        : vm(&v), result(&res), r(&vm->Inner->StringMgr->EmptyNode) {}
    ~BoxArgRetStr_14218b740() {
        if (!vm->ExceptionThrown) {
            result->AssignUnsafe(r);
        }
    }
};

struct UnboxArgStr_14218b740 : BoxArgRetStr_14218b740 {
    Scaleform::GFx::ASString a1;

    UnboxArgStr_14218b740(
        Scaleform::GFx::AS3::VM& v,
        Scaleform::GFx::AS3::Value& res,
        const Scaleform::GFx::ASString& def,
        unsigned int argc,
        const Scaleform::GFx::AS3::Value* argv)
        : BoxArgRetStr_14218b740(v, res), a1(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1fU;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(a1.pNode->pManager + 0x68);
                a1.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14218b740
template <>
void ThunkFunc1<Instances::fl::GlobalObjectCPP, 47, ASString, const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    void* pObj = reinterpret_cast<void*>(obj.ValLo);
    ASStringEmpty_14218b740 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArgStr_14218b740 args(vm, result, *reinterpret_cast<const ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(pObj) + DAT_14657e270.adj;
        DAT_14657e270.fn(self, args.r, args.a1);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14218b740

// @f4 0x14218b890
namespace f4m_14218b890 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[8];
    uint8_t* pManager;
    uint8_t unk10[8];
    uint32_t RefCount;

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

    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
    void AssignUnsafe(const ASString& v);
};

struct StringManager_14218b890 {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};

struct VMInner_14218b890 {
    uint8_t unk00[0x208];
    StringManager_14218b890* StringMgr;
};

class VM {
public:
    uint8_t unk00[0x10];
    VMInner_14218b890* Inner;
    uint8_t unk18[0x90];
    bool ExceptionThrown;
};

struct ThunkInfo {};

namespace Instances {
namespace fl {
class GlobalObjectCPP;
}
}

template <class C, unsigned int Idx, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

struct MemberFnPtr_14218b890 {
    void (*fn)(void*, Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14218b890 DAT_14657e280;

struct ASStringEmpty_14218b890 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14218b890(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14218b890() { pNode->Release(); }
};

struct BoxArgRetStr_14218b890 {
    Scaleform::GFx::AS3::VM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString r;

    BoxArgRetStr_14218b890(Scaleform::GFx::AS3::VM& v, Scaleform::GFx::AS3::Value& res)
        : vm(&v), result(&res), r(&vm->Inner->StringMgr->EmptyNode) {}
    ~BoxArgRetStr_14218b890() {
        if (!vm->ExceptionThrown) {
            result->AssignUnsafe(r);
        }
    }
};

struct UnboxArgStr_14218b890 : BoxArgRetStr_14218b890 {
    Scaleform::GFx::ASString a1;

    UnboxArgStr_14218b890(
        Scaleform::GFx::AS3::VM& v,
        Scaleform::GFx::AS3::Value& res,
        const Scaleform::GFx::ASString& def,
        unsigned int argc,
        const Scaleform::GFx::AS3::Value* argv)
        : BoxArgRetStr_14218b890(v, res), a1(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1fU;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(a1.pNode->pManager + 0x68);
                a1.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14218b890
template <>
void ThunkFunc1<Instances::fl::GlobalObjectCPP, 48, ASString, const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    void* pObj = reinterpret_cast<void*>(obj.ValLo);
    ASStringEmpty_14218b890 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArgStr_14218b890 args(vm, result, *reinterpret_cast<const ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(pObj) + DAT_14657e280.adj;
        DAT_14657e280.fn(self, args.r, args.a1);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14218b890

// @f4 0x14218b9e0
namespace f4m_14218b9e0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[8];
    uint8_t* pManager;
    uint8_t unk10[8];
    uint32_t RefCount;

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

    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
    void AssignUnsafe(const ASString& v);
};

struct StringManager_14218b9e0 {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};

struct VMInner_14218b9e0 {
    uint8_t unk00[0x208];
    StringManager_14218b9e0* StringMgr;
};

class VM {
public:
    uint8_t unk00[0x10];
    VMInner_14218b9e0* Inner;
    uint8_t unk18[0x90];
    bool ExceptionThrown;
};

struct ThunkInfo {};

namespace Instances {
namespace fl {
class GlobalObjectCPP;
}
}

template <class C, unsigned int Idx, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

struct MemberFnPtr_14218b9e0 {
    void (*fn)(void*, Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14218b9e0 DAT_14657e290;

struct ASStringEmpty_14218b9e0 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14218b9e0(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14218b9e0() { pNode->Release(); }
};

struct BoxArgRetStr_14218b9e0 {
    Scaleform::GFx::AS3::VM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString r;

    BoxArgRetStr_14218b9e0(Scaleform::GFx::AS3::VM& v, Scaleform::GFx::AS3::Value& res)
        : vm(&v), result(&res), r(&vm->Inner->StringMgr->EmptyNode) {}
    ~BoxArgRetStr_14218b9e0() {
        if (!vm->ExceptionThrown) {
            result->AssignUnsafe(r);
        }
    }
};

struct UnboxArgStr_14218b9e0 : BoxArgRetStr_14218b9e0 {
    Scaleform::GFx::ASString a1;

    UnboxArgStr_14218b9e0(
        Scaleform::GFx::AS3::VM& v,
        Scaleform::GFx::AS3::Value& res,
        const Scaleform::GFx::ASString& def,
        unsigned int argc,
        const Scaleform::GFx::AS3::Value* argv)
        : BoxArgRetStr_14218b9e0(v, res), a1(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1fU;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(a1.pNode->pManager + 0x68);
                a1.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14218b9e0
template <>
void ThunkFunc1<Instances::fl::GlobalObjectCPP, 49, ASString, const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    void* pObj = reinterpret_cast<void*>(obj.ValLo);
    ASStringEmpty_14218b9e0 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArgStr_14218b9e0 args(vm, result, *reinterpret_cast<const ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(pObj) + DAT_14657e290.adj;
        DAT_14657e290.fn(self, args.r, args.a1);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14218b9e0

// @f4 0x14218bb30
namespace f4m_14218bb30 {
// src: PC_PDB_2019 0x14218bb30
// Scaleform AS3 thunk for GlobalObjectCPP method 50 (one Number argument, returns a Boolean): unboxes the argument (+Infinity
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
namespace Instances
{
namespace fl
{
class __multiple_inheritance GlobalObjectCPP;
}
}

typedef void (Instances::fl::GlobalObjectCPP::*GlobalObjectCPPMethod14218bb30)(bool& result, double a0);
extern GlobalObjectCPPMethod14218bb30 DAT_14657e2a0;   // the thunk's method pointer (code, this adjustment)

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
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Number(double& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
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
void ThunkFunc1<Instances::fl::GlobalObjectCPP, 50, bool, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl::GlobalObjectCPP* self = reinterpret_cast<Instances::fl::GlobalObjectCPP*>(obj.GetObject());
    UnboxArgV1<bool, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657e2a0)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_14218bb30

// @f4 0x14218bc00
namespace f4m_14218bc00 {
// src: PC_PDB_2019 0x14218bc00
// Scaleform AS3 thunk for GlobalObjectCPP method 51 (one Number argument, returns a Boolean): unboxes the argument (+Infinity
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
namespace Instances
{
namespace fl
{
class __multiple_inheritance GlobalObjectCPP;
}
}

typedef void (Instances::fl::GlobalObjectCPP::*GlobalObjectCPPMethod14218bc00)(bool& result, double a0);
extern GlobalObjectCPPMethod14218bc00 DAT_14657e2b0;   // the thunk's method pointer (code, this adjustment)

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
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Number(double& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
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
void ThunkFunc1<Instances::fl::GlobalObjectCPP, 51, bool, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl::GlobalObjectCPP* self = reinterpret_cast<Instances::fl::GlobalObjectCPP*>(obj.GetObject());
    UnboxArgV1<bool, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657e2b0)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_14218bc00

// @f4 0x14218bcd0
namespace f4m_14218bcd0 {
// src: PC_PDB_2019 0x14218bcd0
// Scaleform AS3 thunk for GlobalObjectCPP method 53 (one String argument, returns a Number):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer, and the returned value is boxed into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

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
        double V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~0x1fu) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(4);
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
class __multiple_inheritance GlobalObjectCPP;
}
}

typedef void (Instances::fl::GlobalObjectCPP::*GlobalObjectCPPMethod14218bcd0)(double& result, const ASString& a0);
extern GlobalObjectCPPMethod14218bcd0 DAT_14657e2d0;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc1<Instances::fl::GlobalObjectCPP, 53, double, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl::GlobalObjectCPP* self = reinterpret_cast<Instances::fl::GlobalObjectCPP*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<double, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657e2d0)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_14218bcd0

// @f4 0x14218be10
namespace f4m_14218be10 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_14218be10 {
    union {
        bool VBool;
        uint64_t raw;
    };
    uint64_t hi;
    VU_14218be10() {}
    explicit VU_14218be10(bool b) : VBool(b) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14218be10 value;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetBool(bool b) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_14218be10(b);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

    ~Value();
};

}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14218be10 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14218be10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14218be10 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_14218be10 DAT_14657e300;

static inline Scaleform::GFx::AS3::Value GetDef_14218be10() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_14218be10(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_14218be10 {
    VM_14218be10* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_14218be10(VM_14218be10& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_14218be10() {
        if (!vm->ExceptionThrown) {
            result->SetBool(arg);
        }
    }
};

struct UnboxArgV1_14218be10 : public UnboxArgV0_14218be10 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_14218be10(VM_14218be10& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_14218be10(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14218be10
void FUN_14218be10(
    const void*,
    VM_14218be10& vm,
    const ThunkInfo_14218be10& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_14218be10(GetDef_14218be10()));
    UnboxArgV1_14218be10 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657e300.adj;
        DAT_14657e300.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_14218be10

// @f4 0x14218bf90
namespace f4m_14218bf90 {
struct ASStringNode_14218bf90;
extern void FUN_1421aca00(ASStringNode_14218bf90* node);
struct CheckResult_14218bf90 { bool result; };
struct Value_14218bf90;
struct ASString_14218bf90;
extern CheckResult_14218bf90* FUN_142087920(const Value_14218bf90* val, CheckResult_14218bf90* cr, ASString_14218bf90& out);
extern void FUN_142169e20(void* unbox);

struct ASStringManager_14218bf90;
struct ASStringNode_14218bf90 {
    uint64_t unk00;
    ASStringManager_14218bf90* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14218bf90 {
    uint8_t unk00[0x40];
    ASStringNode_14218bf90 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14218bf90 nullNode;
};

struct ASString_14218bf90 {
    ASStringNode_14218bf90* pNode;

    __forceinline ASString_14218bf90(ASStringNode_14218bf90* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_14218bf90(const ASString_14218bf90& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14218bf90() {
        ASStringNode_14218bf90* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14218bf90* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14218bf90* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct RefObj_14218bf90 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr_14218bf90 {
    RefObj_14218bf90* pObject;

    __forceinline SPtr_14218bf90(RefObj_14218bf90* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr_14218bf90(const SPtr_14218bf90& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr_14218bf90() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj_14218bf90* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                
            }
        }
    }
};

struct VU_14218bf90 {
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

struct Value_14218bf90 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14218bf90 value;

};

struct StringMgrHolder_14218bf90 {
    uint8_t unk00[0x208];
    ASStringManager_14218bf90* stringMgr;
};
struct VM_14218bf90 {
    uint8_t unk00[0x10];
    struct StringMgrHolder_14218bf90* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_14218bf90 { uint64_t a; };
struct BaseB_14218bf90 { uint64_t b; };
struct Target_14218bf90 : BaseA_14218bf90, BaseB_14218bf90 {};

typedef void (Target_14218bf90::*MethodPtr_14218bf90)(SPtr_14218bf90&, const ASString_14218bf90&);
extern MethodPtr_14218bf90 DAT_14657e340;

struct UnboxBase_14218bf90 {
    VM_14218bf90* vm;
    Value_14218bf90* result;
    void* r;

    __forceinline UnboxBase_14218bf90(VM_14218bf90& v, Value_14218bf90& res)
        : vm(&v), result(&res), r(0) {}
};
struct UnboxArgV1_14218bf90 : UnboxBase_14218bf90 {
    ASStringNode_14218bf90* a1Node;

    __forceinline UnboxArgV1_14218bf90(VM_14218bf90& v, Value_14218bf90& res, uint32_t argc, const Value_14218bf90* argv, const ASString_14218bf90& d1)
        : UnboxBase_14218bf90(v, res), a1Node(d1.pNode) {
        ++a1Node->refCount;
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                ASStringNode_14218bf90* nn = &a1Node->pManager->nullNode;
                ++nn->refCount;
                ASStringNode_14218bf90* old = a1Node;
                if (--old->refCount == 0) {
                    FUN_1421aca00(old);
                }
                a1Node = nn;
            } else {
                CheckResult_14218bf90 cr;
                FUN_142087920(&argv[0], &cr, *(ASString_14218bf90*)&a1Node);
            }
        }
    }
    __forceinline ~UnboxArgV1_14218bf90() {
        FUN_142169e20(this);
    }
};

struct ThunkInfo_14218bf90 {};

struct ThunkFunc1_14218bf90 {
    static void Func(const ThunkInfo_14218bf90& ti, VM_14218bf90& vm, const Value_14218bf90& _this, Value_14218bf90& result, uint32_t argc, const Value_14218bf90* argv);
};

// src: PC_PDB_2019 0x14218bf90
void ThunkFunc1_14218bf90::Func(const ThunkInfo_14218bf90& ti, VM_14218bf90& vm, const Value_14218bf90& _this, Value_14218bf90& result, uint32_t argc, const Value_14218bf90* argv) {
    Target_14218bf90* obj = (Target_14218bf90*)_this.value.vptr.p1;
    ASString_14218bf90 def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV1_14218bf90 args(vm, result, argc, argv, def1);
    if (!vm.handleException) {
        (obj->*DAT_14657e340)(*(SPtr_14218bf90*)&args.r, *(const ASString_14218bf90*)&args.a1Node);
    }
}
}   // namespace f4m_14218bf90
