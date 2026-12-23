// src/f4staging/f4blk_1421c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421c20b0
namespace f4m_1421c20b0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* FUN_142087060(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void* FUN_142087920(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        long lValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    FUN_142087060(&arValue, &check, &arOut);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        FUN_142087920(&arValue, &check, &arOut);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    A0 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    A1 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, const ASString&, long>;
}
}
}

// src: PC_PDB_2019 0x1421c20b0
}   // namespace f4m_1421c20b0

// @f4 0x1421c2190
namespace f4m_1421c2190 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" bool FUN_142086f10(const void* apValue);
extern "C" void* FUN_142087920(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        long lValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = FUN_142086f10(&arValue);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        FUN_142087920(&arValue, &check, &arOut);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    A0 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    A1 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, const ASString&, bool>;
}
}
}

// src: PC_PDB_2019 0x1421c2190
}   // namespace f4m_1421c2190

// @f4 0x1421c2270
namespace f4m_1421c2270 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142ee1c10;
extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned long ulValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    FUN_142088350(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_utils
{
class ByteArray
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_utils::ByteArray*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142ee1c10, &temp, &arValue);
    arOut = static_cast<Instances::fl_utils::ByteArray*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1() {}
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, Instances::fl_utils::ByteArray*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1421c2270
}   // namespace f4m_1421c2270

// @f4 0x1421c2340
namespace f4m_1421c2340 {
struct AS3Value_1421c2340;
struct ASStringNode_1421c2340;
struct ASString_1421c2340;

extern "C" {
void FUN_1420c6b30(AS3Value_1421c2340* v);
void FUN_1420c6890(AS3Value_1421c2340* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_1421c2340* outVal, const AS3Value_1421c2340* srcVal);
void FUN_1421aca00(ASStringNode_1421c2340* node);
struct CheckResult_1421c2340 { bool ok; };
CheckResult_1421c2340* FUN_142087920(const AS3Value_1421c2340* self, CheckResult_1421c2340* out, ASString_1421c2340& res);
extern uint8_t DAT_142ec4830;
}

struct ASStringManager_1421c2340 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_1421c2340 {
    uint8_t unk00[0x08];
    ASStringManager_1421c2340* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

struct ASString_1421c2340 {
    ASStringNode_1421c2340* pNode;

    ASString_1421c2340(ASStringNode_1421c2340* n) : pNode(n) {}
    ASString_1421c2340(const ASString_1421c2340& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_1421c2340* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_1421c2340 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_1421c2340() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_1421c2340();
};

AS3Value_1421c2340::~AS3Value_1421c2340() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct VM_1421c2340 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_1421c2340 {
    void* d1;
    ASString_1421c2340 d2;
};

struct UnboxArgV2_1421c2340 {
    VM_1421c2340* vm;
    AS3Value_1421c2340* result;
    void* v1;
    ASString_1421c2340 v2;

    UnboxArgV2_1421c2340() : v2(static_cast<ASStringNode_1421c2340*>(0)) {}
};

// src: PC_PDB_2019 0x1421c2340
UnboxArgV2_1421c2340* FUN_1421c2340(UnboxArgV2_1421c2340* self, VM_1421c2340& vm_, AS3Value_1421c2340& r_, uint32_t argc, const AS3Value_1421c2340* argv, const DefPair_1421c2340& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_1421c2340 conv;
        FUN_1420852c0(&vm_, &DAT_142ec4830, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_1421c2340* nn = reinterpret_cast<ASStringNode_1421c2340*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_1421c2340 cr;
            FUN_142087920(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_1421c2340

// @f4 0x1421c2460
namespace f4m_1421c2460 {
// src: PC_PDB_2019 0x1421c2460

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    unsigned char pad00[8];
    ASStringNode* pLower;
    unsigned char pad10[8];
    long RefCount;
    void ReleaseNode();
    __forceinline void AddRef() { ++RefCount; }
    __forceinline void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString;

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) : Result(r) {}
    __forceinline operator bool() const { return Result; }
};

class Value {
public:
    unsigned long Flags;
    unsigned char pad04[4];
    unsigned __int64 Bonus;
    struct VU { unsigned __int64 v[2]; } value;
    CheckResult Convert2String(Scaleform::GFx::ASString& str) const;
    __forceinline unsigned int GetKind() const { return Flags & 0x1f; }
};

} // namespace AS3

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASString const& other) : pNode(other.pNode) { pNode->AddRef(); }
    __forceinline ASString& operator=(AS3::Value const& v) {
        unsigned int kind = v.GetKind();
        if (((kind - 0xc <= 3) || kind == 0xa) && v.value.v[0] == 0) {
            ASStringNode* pNew = (ASStringNode*)((char*)pNode->pLower + 0x68);
            pNew->AddRef();
            pNode->Release();
            pNode = pNew;
        } else {
            v.Convert2String(*this);
        }
        return *this;
    }
};

namespace AS3 {

class VM {
public:
    unsigned char pad00[0xa8];
    bool HandleException;
};

template <class T> class SPtr {
public:
    T* p;
    __forceinline SPtr() : p(0) {}
};

namespace Instances {
namespace fl_net { class SharedObject; }
}

template <class T> struct Clean { typedef T type; };
template <class T> struct Clean<T const&> { typedef T type; };

template <class A0> struct DefArgs1 {
    typename Clean<A0>::type _0;
};
template <class A0, class A1> struct DefArgs2 : DefArgs1<A0> {
    typename Clean<A1>::type _1;
};

template <class R> class UnboxArgV0 {
public:
    VM& Vm;
    Value& r;
    R result;
    __forceinline UnboxArgV0(VM& vm, Value& res) : Vm(vm), r(res) {}
};

template <class R, class A0> class UnboxArgV1 : public UnboxArgV0<R> {
public:
    Scaleform::GFx::ASString a0;
    __forceinline UnboxArgV1(VM& vm, Value& res, unsigned int argc, Value const* argv, DefArgs1<A0> const& da)
        : UnboxArgV0<R>(vm, res), a0(da._0) {
        if (argc)
            a0 = argv[0];
    }
};

template <class R, class A0, class A1> class UnboxArgV2 : public UnboxArgV1<R, A0> {
public:
    Scaleform::GFx::ASString a1;
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, Value const* argv, DefArgs2<A0, A1> const& da);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <>
Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    Scaleform::GFx::ASString const&,
    Scaleform::GFx::ASString const&>::UnboxArgV2(
        Scaleform::GFx::AS3::VM& vm,
        Scaleform::GFx::AS3::Value& result,
        unsigned int argc,
        Scaleform::GFx::AS3::Value const* argv,
        Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::ASString const&, Scaleform::GFx::ASString const&> const& da)
    : UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
                 Scaleform::GFx::ASString const&>(vm, result, argc, argv, da),
      a1(da._1)
{
    if (!vm.HandleException && argc > 1)
        a1 = argv[1];
}
}   // namespace f4m_1421c2460

// @f4 0x1421c2590
namespace f4m_1421c2590 {
namespace Scaleform { namespace GFx { class ASString; } }

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" void* FUN_142087920(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);
extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringNodeManager
{
public:
    unsigned char m_pad_0000[0x40];         // +0x00
    ASStringNode EmptyStringNode;           // +0x40
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
    unsigned char m_pad_0088[0x208 - 0x88]; // +0x88
    StringNodeManager* pNodeManager;        // +0x208
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(StringManager& arManager)
        : pNode(&arManager.pNodeManager->EmptyStringNode)
    {
        ++pNode->RefCount;
    }
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned long ulValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0x10];         // +0x00
    StringManager& StringManagerRef;        // +0x10
    unsigned char m_pad_0018[0x90];         // +0x18
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    FUN_142088350(&arValue, &check, &arOut);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        FUN_142087920(&arValue, &check, &arOut);
    }
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading(vm.StringManagerRef)
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    A0 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    A1 a1;                                  // +0x20
};

template class UnboxArgV2<ASString, unsigned long, const ASString&>;
}
}
}

// src: PC_PDB_2019 0x1421c2590
}   // namespace f4m_1421c2590

// @f4 0x1421c2680
namespace f4m_1421c2680 {
struct Result_1421c2680 {
    uint8_t unk00[0x20];
    uint8_t flag;                
};

struct Arg2_1421c2680 {
    uint8_t unk00[0xa8];
    uint8_t flag;                
};

struct Arg5_1421c2680 {
    uint8_t unk00[0x40];
    uint8_t unk40;               
};

struct Arg6_1421c2680 {
    uint8_t unk00[0x28];
    uint8_t flag;                
};

void FUN_1421c1ed0(Result_1421c2680* result, Arg2_1421c2680* arg2, void* arg3, uint32_t arg4, Arg5_1421c2680* arg5, Arg6_1421c2680* arg6);
bool FUN_142086f10(void* arg);

Result_1421c2680* FUN_1421c2680(Result_1421c2680* result, Arg2_1421c2680* arg2, void* arg3, uint32_t arg4, Arg5_1421c2680* arg5, Arg6_1421c2680* arg6)
{
    FUN_1421c1ed0(result, arg2, arg3, arg4, arg5, arg6);
    result->flag = arg6->flag;
    if (arg2->flag == 0 && arg4 > 2)
        result->flag = FUN_142086f10(&arg5->unk40);
    return result;
}
}   // namespace f4m_1421c2680

// @f4 0x1421c2700
namespace f4m_1421c2700 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" bool FUN_142086f10(const void* apValue);
extern "C" void* FUN_142087920(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        bool bValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = FUN_142086f10(&arValue);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        FUN_142087920(&arValue, &check, &arOut);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    A0 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    A1 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da),
          a2(argc > 2 ? argv[2] : da._2)
    {
    }

    T3 a2;                                  // +0x20
};

template class UnboxArgV3<const Value, const ASString&, bool, const Value&>;
}
}
}

// src: PC_PDB_2019 0x1421c2700
}   // namespace f4m_1421c2700

// @f4 0x1421c2760
namespace f4m_1421c2760 {
extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* FUN_142087060(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    FUN_142087060(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    FUN_142088350(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue<T3>(argv[2], a2);
    }

    T3 a2;                                  // +0x20
};

namespace Instances
{
namespace fl_utils
{
class ByteArray
{
};
}
}

template class UnboxArgV3<const Value, Instances::fl_utils::ByteArray*, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1421c2760
}   // namespace f4m_1421c2760

// @f4 0x1421c27e0
namespace f4m_1421c27e0 {
struct Object_1421c27e0
{
    uint8_t unk00[0x28];
    void* unk28;                  
};

void FUN_1421c2460(Object_1421c27e0* self, void* arg1, void* arg2, uint32_t mode, void* arg4, void* arg5);

Object_1421c27e0* FUN_1421c27e0(Object_1421c27e0* self, void* arg1, void* arg2, uint32_t mode, void* arg4, void* arg5)
{
    FUN_1421c2460(self, arg1, arg2, mode, arg4, arg5);

    void* result;
    if (mode > 2)
        result = (uint8_t*)arg4 + 0x40;
    else
        result = (uint8_t*)arg5 + 0x10;

    self->unk28 = result;
    return self;
}
}   // namespace f4m_1421c27e0

// @f4 0x1421c2840
namespace f4m_1421c2840 {
extern "C" bool FUN_142086f10(const void* apValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        bool bValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_net
{
class SharedObject
{
};
}
}

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = FUN_142086f10(&arValue);
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading()
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    typename StoredArg<T1>::Type a0;        // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    typename StoredArg<T2>::Type a1;        // +0x20
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    T3 a2;                                  // +0x28
};

template class UnboxArgV3<SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool>;
}
}
}

// src: PC_PDB_2019 0x1421c2840
}   // namespace f4m_1421c2840

// @f4 0x1421c28c0
namespace f4m_1421c28c0 {
extern "C" bool FUN_142086f10(const void* apValue);
extern "C" void* FUN_142087060(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        bool bValue;
        long lValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x28
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    typename StoredArg<W>::Type _3;         // +0x30
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = FUN_142086f10(&arValue);
}

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    FUN_142087060(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    typename StoredArg<T1>::Type a0;        // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    typedef typename StoredArg<T3>::Type A2;

    __forceinline UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv,
                             const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    A2 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    typedef typename StoredArg<T4>::Type A3;

    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(argv[3], a3);
    }

    A3 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, const ASString&, const Value&, bool, long>;
}
}
}

// src: PC_PDB_2019 0x1421c28c0
}   // namespace f4m_1421c28c0

// @f4 0x1421c2970
namespace f4m_1421c2970 {
extern "C" bool FUN_142086f10(const void* apValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        bool bValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_net
{
class SharedObject
{
};
}
}

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    typename StoredArg<W>::Type _3;         // +0x30
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = FUN_142086f10(&arValue);
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading()
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    typename StoredArg<T1>::Type a0;        // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    typename StoredArg<T2>::Type a1;        // +0x20
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    __forceinline UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv,
                             const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da),
          a2(argc > 2 ? argv[2] : da._2)
    {
    }

    T3 a2;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    typedef typename StoredArg<T4>::Type A3;

    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(argv[3], a3);
    }

    A3 a3;                                  // +0x30
};

template class UnboxArgV4<SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&,
                          const Value&, bool>;
}
}
}

// src: PC_PDB_2019 0x1421c2970
}   // namespace f4m_1421c2970

// @f4 0x1421c2a00
namespace f4m_1421c2a00 {
extern "C" bool FUN_142086f10(const void* apValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        bool bValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x28
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    typename StoredArg<W>::Type _3;         // +0x30
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    typename StoredArg<X>::Type _4;         // +0x38
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = FUN_142086f10(&arValue);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    typename StoredArg<T1>::Type a0;        // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    typename StoredArg<T3>::Type a2;        // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    typename StoredArg<T4>::Type a3;        // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, const ASString&, const Value&, bool, long, bool>;
}
}
}

// src: PC_PDB_2019 0x1421c2a00
}   // namespace f4m_1421c2a00

// @f4 0x1421c2ae0
namespace f4m_1421c2ae0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142166e80(ConstructedObject* object);

extern const char DAT_142ec72e0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1421c2ae0(ConstructedObject* object)
{
    FUN_142166e80(object);
    object->vtable = &DAT_142ec72e0;
    return object;
}
}   // namespace f4m_1421c2ae0

// @f4 0x1421c2b10
namespace f4m_1421c2b10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7340[];
void FUN_142216d90(void*);

void* FUN_1421c2b10(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142ec7340;
    return apArg1;
}
}   // namespace f4m_1421c2b10

// @f4 0x1421c2b40
namespace f4m_1421c2b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7520[];
void FUN_142216d90(void*);

void* FUN_1421c2b40(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142ec7520;
    return apArg1;
}
}   // namespace f4m_1421c2b40

// @f4 0x1421c2b70
namespace f4m_1421c2b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7580[];
void FUN_142166e80(void*);

void* FUN_1421c2b70(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ec7580;
    return apArg1;
}
}   // namespace f4m_1421c2b70

// @f4 0x1421c2ba0
namespace f4m_1421c2ba0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec75e0[];
void FUN_142166e80(void*);

void* FUN_1421c2ba0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ec75e0;
    return apArg1;
}
}   // namespace f4m_1421c2ba0

// @f4 0x1421c2be0
namespace f4m_1421c2be0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7640[];
void FUN_142216d90(void*);

void* FUN_1421c2be0(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142ec7640;
    return apArg1;
}
}   // namespace f4m_1421c2be0

// @f4 0x1421c2c10
namespace f4m_1421c2c10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec77c0[];
void FUN_142216d90(void*);

void* FUN_1421c2c10(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142ec77c0;
    return apArg1;
}
}   // namespace f4m_1421c2c10

// @f4 0x1421c2c40
namespace f4m_1421c2c40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7740[];
void FUN_142216df0(void*);

void* FUN_1421c2c40(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142ec7740;
    return apArg1;
}
}   // namespace f4m_1421c2c40

// @f4 0x1421c2c70
namespace f4m_1421c2c70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec76a0[];
void FUN_142216e20(void*);

void* FUN_1421c2c70(Object* apArg1)
{
    FUN_142216e20(apArg1);
    apArg1->m0 = DAT_142ec76a0;
    return apArg1;
}
}   // namespace f4m_1421c2c70

// @f4 0x1421c2cc0
namespace f4m_1421c2cc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7cc0[];
void FUN_142166e80(void*);

void* FUN_1421c2cc0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ec7cc0;
    return apArg1;
}
}   // namespace f4m_1421c2cc0

// @f4 0x1421c2cf0
namespace f4m_1421c2cf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
};

extern unsigned char DAT_142ec7d20[];
void FUN_14205f840(void*);

void* FUN_1421c2cf0(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ec7d20;
    apArg1->m50 = 0;
    apArg1->m54 = 3;
    apArg1->m58 = 3;
    return apArg1;
}
}   // namespace f4m_1421c2cf0

// @f4 0x1421c2d30
namespace f4m_1421c2d30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7df0[];
void FUN_142166e80(void*);

void* FUN_1421c2d30(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ec7df0;
    return apArg1;
}
}   // namespace f4m_1421c2d30

// @f4 0x1421c2d60
namespace f4m_1421c2d60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7fc0[];
void FUN_142216d90(void*);

void* FUN_1421c2d60(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142ec7fc0;
    return apArg1;
}
}   // namespace f4m_1421c2d60

// @f4 0x1421c2d90
namespace f4m_1421c2d90 {
extern uint8_t DAT_142ec8020[];
extern void FUN_14205f840(void);

uint64_t * FUN_1421c2d90(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec8020);
  argument1[10] = 0;
  return argument1;
}
}   // namespace f4m_1421c2d90

// @f4 0x1421c2dc0
namespace f4m_1421c2dc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7f40[];
void FUN_142216df0(void*);

void* FUN_1421c2dc0(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142ec7f40;
    return apArg1;
}
}   // namespace f4m_1421c2dc0

// @f4 0x1421c2df0
namespace f4m_1421c2df0 {
extern uint8_t DAT_142ec7ea0[];
extern void FUN_142122ec0(uint64_t);
extern void FUN_142216e20(void);

uint64_t * FUN_1421c2df0(uint64_t *argument1)
{
  FUN_142216e20();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec7ea0);
  argument1[0xb] = 0;
  FUN_142122ec0((uint64_t)(argument1 + 0xc));
  FUN_142122ec0((uint64_t)(argument1 + 0xd));
  return argument1;
}
}   // namespace f4m_1421c2df0

// @f4 0x1421c2e30
namespace f4m_1421c2e30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec80f0[];
void FUN_142166e80(void*);

void* FUN_1421c2e30(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ec80f0;
    return apArg1;
}
}   // namespace f4m_1421c2e30

// @f4 0x1421c2e60
namespace f4m_1421c2e60 {
struct Object_1421c2e60
{
    const void* vtable;          
    uint8_t unk08[0x48];         
    const char* flushed;         
    const char* pending;         
};

void FUN_14205f840(Object_1421c2e60* object);

extern const char DAT_142ec8150;

Object_1421c2e60* FUN_1421c2e60(Object_1421c2e60* object)
{
    FUN_14205f840(object);
    object->vtable = &DAT_142ec8150;
    object->flushed = "flushed";
    object->pending = "pending";
    return object;
}
}   // namespace f4m_1421c2e60

// @f4 0x1421c2ec0
namespace f4m_1421c2ec0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec87b0[];
void FUN_142216d90(void*);

void* FUN_1421c2ec0(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142ec87b0;
    return apArg1;
}
}   // namespace f4m_1421c2ec0

// @f4 0x1421c2ef0
namespace f4m_1421c2ef0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8730[];
void FUN_142216df0(void*);

void* FUN_1421c2ef0(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142ec8730;
    return apArg1;
}
}   // namespace f4m_1421c2ef0

// @f4 0x1421c2f20
namespace f4m_1421c2f20 {
// src: PC_PDB_2019 0x1421c2f20

// The instance vtable of this class, written by its constructor.
extern "C" const char DAT_142ec8690[];

namespace Scaleform { namespace GFx { namespace AS3 {

namespace InstanceTraits
{
class Traits;
}

namespace Instances
{

namespace fl_events
{

// ActionScript object that can carry event listeners; the members below it belong to its own
// base classes and are not touched here.
class EventDispatcher
{
protected:
    const void* vfptr;   // 0x00
    void* unk08;         // 0x08
    void* unk10;         // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
    void* unk30;         // 0x30
    void* unk38;         // 0x38
    void* unk40;         // 0x40
    void* unk48;         // 0x48
    void* unk50;         // 0x50

    explicit EventDispatcher(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

}

namespace fl_net
{

// The AS3 Socket object. Its two settings are packed into the same 32-bit unit after the base.
class Socket : public fl_events::EventDispatcher
{
public:
    // ObjectEncodingValue: the default object encoding is AMF3, which is 3.
    enum { ObjectEncoding_AMF3 = 3 };
    // EndianValue: little endian is 0.
    enum { Endian_Little = 0 };

protected:
    explicit Socket(Scaleform::GFx::AS3::InstanceTraits::Traits& t);

    unsigned EncodingType : 3;   // 0x58
    unsigned EndianType : 2;
};

Socket::Socket(Scaleform::GFx::AS3::InstanceTraits::Traits& t)
    : fl_events::EventDispatcher(t)
{
    vfptr = DAT_142ec8690;
    EncodingType = ObjectEncoding_AMF3;
    EndianType = Endian_Little;
}

}

}

} } }
}   // namespace f4m_1421c2f20

// @f4 0x1421c2f50
namespace f4m_1421c2f50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8aa0[];
void FUN_142216d90(void*);

void* FUN_1421c2f50(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142ec8aa0;
    return apArg1;
}
}   // namespace f4m_1421c2f50

// @f4 0x1421c2f80
namespace f4m_1421c2f80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8a20[];
void FUN_142216df0(void*);

void* FUN_1421c2f80(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142ec8a20;
    return apArg1;
}
}   // namespace f4m_1421c2f80

// @f4 0x1421c2fb0
namespace f4m_1421c2fb0 {
struct RefCounted_1421c2fb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

struct Inner_1421c2fb0
{
    uint8_t unk00[0x208];
    RefCounted_1421c2fb0* unk208;
};

struct Mid_1421c2fb0
{
    uint8_t unk00[0x10];
    Inner_1421c2fb0* unk10;
};

struct Outer_1421c2fb0
{
    uint8_t unk00[0x80];
    Mid_1421c2fb0* unk80;
};

struct Base_1421c2fb0
{
    uint8_t unk00[0x28];
    Outer_1421c2fb0* unk28;
};

struct Object_1421c2fb0
{
    void* vtable;               
    uint8_t unk08[0x50];
    uint64_t unk58;
    uint32_t unk60;
    uint32_t unk64;
    uint64_t unk68;
    uint8_t unk70[0x10];
    RefCounted_1421c2fb0* unk80;
};

extern void* DAT_142ec8980;
extern const char DAT_142d1a378[];

void FUN_142216e20(Object_1421c2fb0* object);
void FUN_1421ab6f0(RefCounted_1421c2fb0** slot, const char* name);

Object_1421c2fb0* FUN_1421c2fb0(Object_1421c2fb0* object)
{
    FUN_142216e20(object);
    object->vtable = &DAT_142ec8980;
    object->unk58 = 0;
    object->unk60 = 0;
    object->unk68 = 0;

    Base_1421c2fb0* base = (Base_1421c2fb0*)object;
    Outer_1421c2fb0* outer = base->unk28;
    Mid_1421c2fb0* mid = outer->unk80;
    Inner_1421c2fb0* inner = mid->unk10;
    RefCounted_1421c2fb0* ref = (RefCounted_1421c2fb0*)((uint8_t*)inner->unk208 + 0x40);

    object->unk80 = ref;
    ++ref->unk18;

    FUN_1421ab6f0(&object->unk80, DAT_142d1a378);
    return object;
}
}   // namespace f4m_1421c2fb0
