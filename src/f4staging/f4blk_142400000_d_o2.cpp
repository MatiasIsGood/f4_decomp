// src/f4staging/f4blk_142400000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14240d040
namespace f4m_14240d040 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142088350(unsigned long& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_display {
class InteractiveObject;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.FUN_142088350(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV1<SPtr<Instances::fl_display::InteractiveObject>, unsigned long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14240d040

// @f4 0x14240d090
namespace f4m_14240d090 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142088350(unsigned long& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_display {
class Sprite;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.FUN_142088350(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV1<SPtr<Instances::fl_display::Sprite>, unsigned long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14240d090

// @f4 0x14240d220
namespace f4m_14240d220 {
extern "C" void FUN_142088350(void* context, void* scratch, uint32_t* value);

struct Result
{
    void* first;
    void* second;
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t value;
};

Result* FUN_14240d220(Result* result, void* first, void* second, uint32_t flag, void* context, const uint32_t& source)
{
    result->second = second;
    result->first = first;
    result->unknown010 = 0;
    uint32_t loadedValue = source;
    uint32_t* value = &result->value;
    *value = loadedValue;
    if (flag != 0)
    {
        uint32_t scratch;
        FUN_142088350(context, &scratch, value);
    }
    return result;
}
}   // namespace f4m_14240d220

// @f4 0x14240d260
namespace f4m_14240d260 {
struct ScriptValue {
    uint32_t flags;
    void* data;
    void* extra;
};

struct ScriptResult {
    void* owner;
    void* name;
    uint8_t resolved;
    void* handle;
};

extern char DAT_142ed5d90;
void FUN_1420852c0(void* owner, char* table, ScriptValue* value, void* argument);
void FUN_1420c6b30(ScriptValue* value);
void FUN_1420c6890(ScriptValue* value);

ScriptResult* FUN_14240d260(ScriptResult* result, void* owner, void* name, int hasValue, void* argument, void** source)
{
    result->owner = owner;
    result->name = name;
    result->resolved = 0;
    result->handle = *source;
    if (hasValue != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        FUN_1420852c0(owner, &DAT_142ed5d90, &value, argument);
        result->handle = value.extra;
        int kind = value.flags & 0x1f;
        if (kind > 9) {
            bool heap = (value.flags >> 9 & 1) != 0;
            if (heap)
                FUN_1420c6b30(&value);
            else
                FUN_1420c6890(&value);
        }
    }
    return result;
}
}   // namespace f4m_14240d260

// @f4 0x14240d2f0
namespace f4m_14240d2f0 {
struct ScriptValue {
    uint32_t flags;
    void* data;
    void* extra;
};

struct ScriptResult {
    void* owner;
    void* name;
    uint8_t resolved;
    void* handle;
};

extern char DAT_142f031b0;
void FUN_1420852c0(void* owner, char* table, ScriptValue* value, void* argument);
void FUN_1420c6b30(ScriptValue* value);
void FUN_1420c6890(ScriptValue* value);

ScriptResult* FUN_14240d2f0(ScriptResult* result, void* owner, void* name, int hasValue, void* argument, void** source)
{
    result->owner = owner;
    result->name = name;
    result->resolved = 0;
    result->handle = *source;
    if (hasValue != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        FUN_1420852c0(owner, &DAT_142f031b0, &value, argument);
        result->handle = value.extra;
        int kind = value.flags & 0x1f;
        if (kind > 9) {
            bool heap = (value.flags >> 9 & 1) != 0;
            if (heap)
                FUN_1420c6b30(&value);
            else
                FUN_1420c6890(&value);
        }
    }
    return result;
}
}   // namespace f4m_14240d2f0

// @f4 0x14240d380
namespace f4m_14240d380 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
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

template class UnboxArgV2<const Value, const ASString&, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x14240d380
}   // namespace f4m_14240d380

// @f4 0x14240d460
namespace f4m_14240d460 {
struct AS3Value_14240d460;
struct ASStringNode_14240d460;
struct ASString_14240d460;

extern "C" {
void FUN_1420c6b30(AS3Value_14240d460* v);
void FUN_1420c6890(AS3Value_14240d460* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_14240d460* outVal, const AS3Value_14240d460* srcVal);
void FUN_1421aca00(ASStringNode_14240d460* node);
struct CheckResult_14240d460 { bool ok; };
CheckResult_14240d460* FUN_142087920(const AS3Value_14240d460* self, CheckResult_14240d460* out, ASString_14240d460& res);
extern uint8_t DAT_142ed8680;
}

struct ASStringManager_14240d460 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_14240d460 {
    uint8_t unk00[0x08];
    ASStringManager_14240d460* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

struct ASString_14240d460 {
    ASStringNode_14240d460* pNode;

    ASString_14240d460(ASStringNode_14240d460* n) : pNode(n) {}
    ASString_14240d460(const ASString_14240d460& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_14240d460* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_14240d460 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_14240d460() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_14240d460();
};

AS3Value_14240d460::~AS3Value_14240d460() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct VM_14240d460 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_14240d460 {
    void* d1;
    ASString_14240d460 d2;
};

struct UnboxArgV2_14240d460 {
    VM_14240d460* vm;
    AS3Value_14240d460* result;
    void* v1;
    ASString_14240d460 v2;

    UnboxArgV2_14240d460() : v2(static_cast<ASStringNode_14240d460*>(0)) {}
};

// src: PC_PDB_2019 0x14240d460
UnboxArgV2_14240d460* FUN_14240d460(UnboxArgV2_14240d460* self, VM_14240d460& vm_, AS3Value_14240d460& r_, uint32_t argc, const AS3Value_14240d460* argv, const DefPair_14240d460& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_14240d460 conv;
        FUN_1420852c0(&vm_, &DAT_142ed8680, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_14240d460* nn = reinterpret_cast<ASStringNode_14240d460*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_14240d460 cr;
            FUN_142087920(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_14240d460

// @f4 0x14240d9b0
namespace f4m_14240d9b0 {
struct AS3Value_14240d9b0;
struct ASStringNode_14240d9b0;
struct ASString_14240d9b0;

extern "C" {
void FUN_1420c6b30(AS3Value_14240d9b0* v);
void FUN_1420c6890(AS3Value_14240d9b0* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_14240d9b0* outVal, const AS3Value_14240d9b0* srcVal);
void FUN_1421aca00(ASStringNode_14240d9b0* node);
struct CheckResult_14240d9b0 { bool ok; };
CheckResult_14240d9b0* FUN_142087920(const AS3Value_14240d9b0* self, CheckResult_14240d9b0* out, ASString_14240d9b0& res);
extern uint8_t DAT_142ed7ff0;
}

struct ASStringManager_14240d9b0 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_14240d9b0 {
    uint8_t unk00[0x08];
    ASStringManager_14240d9b0* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

struct ASString_14240d9b0 {
    ASStringNode_14240d9b0* pNode;

    ASString_14240d9b0(ASStringNode_14240d9b0* n) : pNode(n) {}
    ASString_14240d9b0(const ASString_14240d9b0& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_14240d9b0* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_14240d9b0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_14240d9b0() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_14240d9b0();
};

AS3Value_14240d9b0::~AS3Value_14240d9b0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct VM_14240d9b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_14240d9b0 {
    void* d1;
    ASString_14240d9b0 d2;
};

struct UnboxArgV2_14240d9b0 {
    VM_14240d9b0* vm;
    AS3Value_14240d9b0* result;
    void* v1;
    ASString_14240d9b0 v2;

    UnboxArgV2_14240d9b0() : v2(static_cast<ASStringNode_14240d9b0*>(0)) {}
};

// src: PC_PDB_2019 0x14240d9b0
UnboxArgV2_14240d9b0* FUN_14240d9b0(UnboxArgV2_14240d9b0* self, VM_14240d9b0& vm_, AS3Value_14240d9b0& r_, uint32_t argc, const AS3Value_14240d9b0* argv, const DefPair_14240d9b0& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_14240d9b0 conv;
        FUN_1420852c0(&vm_, &DAT_142ed7ff0, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_14240d9b0* nn = reinterpret_cast<ASStringNode_14240d9b0*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_14240d9b0 cr;
            FUN_142087920(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_14240d9b0

// @f4 0x14240dad0
namespace f4m_14240dad0 {
// Result of a conversion: a one-byte status object.
class CheckResult {
public:
    CheckResult(bool r) : result(r) {}
    bool result;
};

// Scripting value: kind flags, a bonus pointer and the payload.
struct Value {
    uint32_t flags;   // 0x00
    uint32_t unk04;   // 0x04
    void* bonus;      // 0x08
    void* object;     // 0x10
    void* extra;      // 0x18

    Value() : flags(0), bonus(0) {}
    int GetKind() const { return flags & 0x1f; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }
    void FUN_1420c6b30();
    void FUN_1420c6890();
    CheckResult FUN_142088350(uint32_t& out) const;
};

void FUN_1420852c0(void* vm, const void* traits, Value& result, const Value& source);

extern const char DAT_142ed7ff0[];

struct ScriptVM;
inline bool IsException(const ScriptVM& vm) { return *(reinterpret_cast<const uint8_t*>(&vm) + 0xa8) != 0; }

// Default values for the two unboxed arguments.
struct DefaultArgs {
    void* a0;      // 0x00
    uint32_t a1;   // 0x08
};

// Unboxed arguments of a two-argument native: an object and an unsigned int.
struct UnboxArgs {
    ScriptVM* vm;     // 0x00
    Value* result;    // 0x08
    void* a0;         // 0x10
    uint32_t a1;      // 0x18

    UnboxArgs* FUN_14240dad0(ScriptVM& vm, Value& result, unsigned argc, const Value* argv, const DefaultArgs& defaults);
};

UnboxArgs* UnboxArgs::FUN_14240dad0(ScriptVM& machine, Value& out, unsigned argc, const Value* argv, const DefaultArgs& defaults)
{
    vm = &machine;
    result = &out;
    a0 = defaults.a0;
    if (argc != 0) {
        Value converted;
        FUN_1420852c0(&machine, DAT_142ed7ff0, converted, argv[0]);
        a0 = converted.object;
        if (converted.GetKind() > 9) {
            if (converted.IsWeakRef())
                converted.FUN_1420c6b30();
            else
                converted.FUN_1420c6890();
        }
    }
    a1 = defaults.a1;
    if (!IsException(machine) && argc > 1)
        argv[1].FUN_142088350(a1);
    return this;
}
}   // namespace f4m_14240dad0

// @f4 0x14240dba0
namespace f4m_14240dba0 {
extern char DAT_142f031b0;

struct Variable_14240dba0
{
    uint32_t flags;             // 0x00 (low 5 bits: type, bit 9: kind)
    uint32_t pad04;
    void* data;                 // 0x08
    void* result;               // 0x10

    bool IsHeap() const { return (flags >> 9) & 1; }
};

struct Extra_14240dba0
{
    char pad00[0x20];
    char member[1];             // 0x20
};

struct Settings_14240dba0
{
    void* value;                // 0x00
    char* option;               // 0x08
};

void FUN_1420852c0(void* owner, void* name, Variable_14240dba0* out, Extra_14240dba0* extra);
void FUN_1420c6b30(Variable_14240dba0* variable);
void FUN_1420c6890(Variable_14240dba0* variable);

struct Binding_14240dba0
{
    void* owner;                // 0x00
    void* second;               // 0x08
    void* value;                // 0x10
    char* member;               // 0x18

    Binding_14240dba0* FUN_14240dba0(void* ownerIn, void* secondIn, uint32_t count, Extra_14240dba0* extra, Settings_14240dba0* settings);
};

Binding_14240dba0* Binding_14240dba0::FUN_14240dba0(void* ownerIn, void* secondIn, uint32_t count, Extra_14240dba0* extra, Settings_14240dba0* settings)
{
    Extra_14240dba0* e = extra;
    owner = ownerIn;
    second = secondIn;
    value = settings->value;
    if (count)
    {
        Variable_14240dba0 variable;
        variable.flags = 0;
        variable.data = 0;
        FUN_1420852c0(ownerIn, &DAT_142f031b0, &variable, extra);
        value = variable.result;
        if ((int)(variable.flags & 0x1f) > 9)
        {
            if (variable.IsHeap())
                FUN_1420c6b30(&variable);
            else
                FUN_1420c6890(&variable);
        }
    }
    member = count > 1 ? e->member : (char*)&settings->option;
    return this;
}
}   // namespace f4m_14240dba0

// @f4 0x14240dc60
namespace f4m_14240dc60 {
struct AS3Value_14240dc60;
struct ASStringNode_14240dc60;
struct ASString_14240dc60;

extern "C" {
void FUN_1420c6b30(AS3Value_14240dc60* v);
void FUN_1420c6890(AS3Value_14240dc60* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_14240dc60* outVal, const AS3Value_14240dc60* srcVal);
void FUN_1421aca00(ASStringNode_14240dc60* node);
struct CheckResult_14240dc60 { bool ok; };
CheckResult_14240dc60* FUN_142087920(const AS3Value_14240dc60* self, CheckResult_14240dc60* out, ASString_14240dc60& res);
extern uint8_t DAT_142f031b0;
}

struct ASStringManager_14240dc60 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_14240dc60 {
    uint8_t unk00[0x08];
    ASStringManager_14240dc60* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

struct ASString_14240dc60 {
    ASStringNode_14240dc60* pNode;

    ASString_14240dc60(ASStringNode_14240dc60* n) : pNode(n) {}
    ASString_14240dc60(const ASString_14240dc60& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_14240dc60* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_14240dc60 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_14240dc60() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_14240dc60();
};

AS3Value_14240dc60::~AS3Value_14240dc60() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct VM_14240dc60 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_14240dc60 {
    void* d1;
    ASString_14240dc60 d2;
};

struct UnboxArgV2_14240dc60 {
    VM_14240dc60* vm;
    AS3Value_14240dc60* result;
    void* v1;
    ASString_14240dc60 v2;

    UnboxArgV2_14240dc60() : v2(static_cast<ASStringNode_14240dc60*>(0)) {}
};

// src: PC_PDB_2019 0x14240dc60
UnboxArgV2_14240dc60* FUN_14240dc60(UnboxArgV2_14240dc60* self, VM_14240dc60& vm_, AS3Value_14240dc60& r_, uint32_t argc, const AS3Value_14240dc60* argv, const DefPair_14240dc60& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_14240dc60 conv;
        FUN_1420852c0(&vm_, &DAT_142f031b0, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_14240dc60* nn = reinterpret_cast<ASStringNode_14240dc60*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_14240dc60 cr;
            FUN_142087920(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_14240dc60

// @f4 0x14240df30
namespace f4m_14240df30 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();
    // Scaleform::GFx::AS3::Value::Convert2Boolean  // src: modding community (Buffout 4 PDB)
    bool FUN_142086f10() const;
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142088350(unsigned long& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A bool argument: Value::Convert2Boolean.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, bool& out)
{
    out = value.FUN_142086f10();
}

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.FUN_142088350(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<Value, bool, unsigned long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<bool, unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14240df30

// @f4 0x14240dfb0
namespace f4m_14240dfb0 {
struct Slot_14240dfb0 {
    uint8_t unk00[0x20];
};

struct Source_14240dfb0 {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct Result_14240dfb0 {
    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
    uint64_t value18;
    uint64_t value20;
};

uint8_t* FUN_1420872e0(Slot_14240dfb0* slot, uint32_t* scratch, uint64_t* value);

Result_14240dfb0* FUN_14240dfb0(Result_14240dfb0* result, uint64_t a, uint64_t b, uint32_t count,
                                Slot_14240dfb0* slots, uint64_t* source)
{
    uint32_t scratch;
    result->value08 = b;
    result->value00 = a;
    result->value10 = 0;
    result->value18 = source[0];
    if (count != 0)
        FUN_1420872e0(&slots[0], &scratch, &result->value18);
    result->value20 = source[1];
    if (*(uint8_t*)((uint8_t*)a + 0xa8) == 0 && count > 1)
        FUN_1420872e0(&slots[1], &scratch, &result->value20);
    return result;
}
}   // namespace f4m_14240dfb0
