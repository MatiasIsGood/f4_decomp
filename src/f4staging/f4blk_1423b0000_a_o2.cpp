// src/f4staging/f4blk_1423b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423ba040
namespace f4m_1423ba040 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_1465925f0;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423ba040(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_1465925f0)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423ba040

// @f4 0x1423ba0b0
namespace f4m_1423ba0b0 {
// Unknown purpose: computes a value, passes it through an optional list of modifiers, then hands it to a
// handler stored as a global pointer to member unless the owner's flag at +0xa8 is set.
class __multiple_inheritance Target;
struct Owner;

struct Holder {
    void* unk00;
    void* unk08;
    Target* target;
};

typedef void (Target::*Handler)(void* arg, double value);

extern Handler DAT_146592600;

double FUN_1421ae900(void* context, Owner* owner, Holder* holder, void* arg);
void FUN_1420872e0(void* modifiers, uint32_t* count, double* value);

struct Params {
    Owner* owner;
    void* arg;
    double value;
};

void FUN_1423ba0b0(void* context, Owner* owner, Holder* holder, void* arg, uint32_t count, void* modifiers)
{
    Target* target = holder->target;
    Params params;
    params.value = FUN_1421ae900(context, owner, holder, arg);
    params.owner = owner;
    params.arg = arg;
    if (count > 0) {
        FUN_1420872e0(modifiers, &count, &params.value);
    }
    bool disabled = *((bool*)owner + 0xa8);
    if (!disabled) {
        (target->*DAT_146592600)(params.arg, params.value);
    }
}
}   // namespace f4m_1423ba0b0

// @f4 0x1423ba140
namespace f4m_1423ba140 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146592610;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423ba140(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592610)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423ba140

// @f4 0x1423ba1b0
namespace f4m_1423ba1b0 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423ba1b0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423ba1b0

// @f4 0x1423ba1d0
namespace f4m_1423ba1d0 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423ba1d0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423ba1d0

// @f4 0x1423ba1f0
namespace f4m_1423ba1f0 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423ba1f0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423ba1f0

// @f4 0x1423ba210
namespace f4m_1423ba210 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423ba210(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423ba210

// @f4 0x1423ba230
namespace f4m_1423ba230 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423ba230(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423ba230

// @f4 0x1423ba260
namespace f4m_1423ba260 {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char DAT_142f05fe0[];

void FUN_1420852c0(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void FUN_1420c6b30(void* a_value);
void FUN_1420c6890(void* a_value);

void FUN_1423ba260(void* a_owner, unsigned __int64* a_out, void* a_extra)
{
    struct TempValue
    {
        unsigned int     type;
        unsigned __int64 objectInterface;
        unsigned __int64 data;
    };
    TempValue value;
    value.type = 0;
    value.objectInterface = 0;
    FUN_1420852c0(a_owner, DAT_142f05fe0, &value, a_extra);
    *a_out = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) FUN_1420c6b30(&value); else FUN_1420c6890(&value);
    }
}
}   // namespace f4m_1423ba260

// @f4 0x1423ba2c0
namespace f4m_1423ba2c0 {
// Releases a reference to an engine object.  src: reasoned name
extern "C" void FUN_1420c6790(void* object);

// Stores the object in a pending-reference record.  src: reasoned name
extern "C" void FUN_142081560(void* record, void* object);

// A reference-counted object: its count shares a word with flag bits at 0x20.
// src: reasoned name
struct RefObject {
    uint8_t pad00[0x20];
    uint32_t refCount;  // 0x20
};

// The slot holding the referenced object; the low bit may carry a tag.
// src: reasoned name
struct RefSlot {
    void* value;  // 0x00
};

// Bumps the object's count, hands it to the record and then drops the
// temporary reference again.  src: reasoned name
void RefSlot_Reset(void* record, RefSlot* slot)
{
    void* object = slot->value;
    if (object != NULL) {
        RefObject* ref = (RefObject*)object;
        ref->refCount = (ref->refCount + 1) & 0x8fbfffff;
    }

    FUN_142081560(record, object);

    if (object != NULL && ((uintptr_t)object & 1) == 0) {
        RefObject* ref = (RefObject*)object;
        uint32_t count = ref->refCount;
        if ((count & 0x3fffff) != 0) {
            ref->refCount = count - 1;
            FUN_1420c6790(object);
        }
    }
}
}   // namespace f4m_1423ba2c0

// @f4 0x1423ba3f0
namespace f4m_1423ba3f0 {
// FUN_1423ba3f0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423ba3f0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423ba3f0 a_pred);

void FUN_1423ba3f0(void* a_first, void* a_last, Less_1423ba3f0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423ba3f0

// @f4 0x1423ba400
namespace f4m_1423ba400 {
// FUN_1423ba400: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423ba400 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423ba400 a_pred);

void FUN_1423ba400(void* a_first, void* a_last, Less_1423ba400 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423ba400

// @f4 0x1423ba410
namespace f4m_1423ba410 {
// FUN_1423ba410: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423ba410 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423ba410 a_pred);

void FUN_1423ba410(void* a_first, void* a_last, Less_1423ba410 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423ba410

// @f4 0x1423ba420
namespace f4m_1423ba420 {
struct ScriptValue;
struct ScriptObject;
struct ObjectPointer {
    ScriptObject* object;
    explicit ObjectPointer(ScriptObject* source) : object(source) {}
};

extern void FUN_1420be0d0(ScriptValue* value, ScriptObject* object);

void FUN_1423ba420(ScriptValue* value, ObjectPointer object) {
    FUN_1420be0d0(value, object.object);
}
}   // namespace f4m_1423ba420

// @f4 0x1423ba430
namespace f4m_1423ba430 {
// FUN_1423ba430: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423ba430 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423ba430 a_pred);

void FUN_1423ba430(void* a_first, void* a_last, Less_1423ba430 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423ba430

// @f4 0x1423ba440
namespace f4m_1423ba440 {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void FUN_1420852c0(void* a, void* descriptor, Result* out, uint64_t key);
extern void FUN_1420c6b30(Result* r);
extern void FUN_1420c6890(Result* r);
extern char DAT_142f05fe0;

void FUN_1423ba440(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    FUN_1420852c0(a, &DAT_142f05fe0, &result, e + ((uint64_t)b << 5));

    *c = result.field_10;

    uint32_t flags = result.flags;
    int kind = flags & 0x1f;
    if (kind > 9) {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
}
}   // namespace f4m_1423ba440

// @f4 0x1423ba4b0
namespace f4m_1423ba4b0 {
struct Var_1423ba4b0
{
    uint32_t type;      // 0x00
    uint64_t value;     // 0x08
    uint64_t result;    // 0x10

    int8_t GetType() const { return (int8_t)(type & 0x1f); }
    bool IsHeap() const { return (type >> 9) & 1; }
};

void FUN_1420852c0(void* a, void* table, Var_1423ba4b0* out);
void FUN_1420c6b30(Var_1423ba4b0* v);
void FUN_1420c6890(Var_1423ba4b0* v);
extern char DAT_142f05fe0;

void* FUN_1423ba4b0(void* self, void* a, uint64_t* dst)
{
    Var_1423ba4b0 v;
    v.type = 0;
    v.value = 0;
    FUN_1420852c0(a, &DAT_142f05fe0, &v);
    *dst = v.result;
    if ((int)(v.type & 0x1f) > 9)
    {
        if (v.IsHeap()) FUN_1420c6b30(&v); else FUN_1420c6890(&v);
    }
    return self;
}
}   // namespace f4m_1423ba4b0

// @f4 0x1423ba530
namespace f4m_1423ba530 {
struct FUN_1423ba530_Entry {
    uint8_t base[0x20];
    uint32_t refCount;
};

struct FUN_1423ba530_Handle {
    FUN_1423ba530_Entry* entry;
};

void FUN_142081560(void* target, FUN_1423ba530_Entry* entry);
void FUN_1420c6790(FUN_1423ba530_Entry* entry);

// Passes the handle's entry to the target and then drops the handle: tagged handles are untagged, pooled entries lose a reference.
void* FUN_1423ba530(void* result, void* target, FUN_1423ba530_Handle* handle)
{
    FUN_142081560(target, handle->entry);
    FUN_1423ba530_Entry* entry = handle->entry;
    if (entry) {
        if ((uintptr_t)entry & 1) {
            handle->entry = (FUN_1423ba530_Entry*)((uintptr_t)entry - 1);
        } else if (entry->refCount & 0x3fffff) {
            --entry->refCount;
            FUN_1420c6790(entry);
        }
    }
    return result;
}
}   // namespace f4m_1423ba530

// @f4 0x1423ba670
namespace f4m_1423ba670 {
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
    // Scaleform::GFx::AS3::Value::Convert2Number  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_1420872e0(double& result) const;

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

// A double argument: Value::Convert2Number.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, double& out)
{
    value.FUN_1420872e0(out);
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
template UnboxArgV1<Value, double>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<double>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423ba670

// @f4 0x1423ba7d0
namespace f4m_1423ba7d0 {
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
    // Scaleform::GFx::AS3::Value::Convert2Number  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_1420872e0(double& result) const;
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142087060(long& result) const;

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

// A double argument: Value::Convert2Number.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, double& out)
{
    value.FUN_1420872e0(out);
}

// A long argument: Value::Convert2Int32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, long& out)
{
    value.FUN_142087060(out);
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
template UnboxArgV2<Value, double, long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<double, long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423ba7d0

// @f4 0x1423ba860
namespace f4m_1423ba860 {
// src: reasoned name
struct Result_1423ba860 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: reasoned name
struct Context_1423ba860 {
    uint64_t unk00;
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
    uint64_t unka0;
    uint8_t flag;   // 0xa8
};

// src: reasoned name
struct Source_1423ba860 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: reasoned name
struct Frame_1423ba860 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: reasoned name
struct Variant_1423ba860 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_1423ba860* FUN_1423ba7d0(Result_1423ba860* self, Context_1423ba860* context, void* arg3, uint32_t count, Frame_1423ba860* frame, Source_1423ba860* source);
void FUN_1420852c0(Context_1423ba860* context, const void* name, Variant_1423ba860* out, uint64_t* slot);
void FUN_1420c6b30(Variant_1423ba860* variant);
void FUN_1420c6890(Variant_1423ba860* variant);
extern char DAT_142f068c0;

inline void Variant_1423ba860::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
}

Result_1423ba860* FUN_1423ba860(Result_1423ba860* self, Context_1423ba860* context, void* arg3, uint32_t count, Frame_1423ba860* frame, Source_1423ba860* source)
{
    FUN_1423ba7d0(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant_1423ba860 variant;
        variant.bits = 0;
        variant.value = 0;
        FUN_1420852c0(context, &DAT_142f068c0, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_1423ba860

// @f4 0x1423ba930
namespace f4m_1423ba930 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142216d90(ConstructedObject* object);

extern const char DAT_142f06be0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1423ba930(ConstructedObject* object)
{
    FUN_142216d90(object);
    object->vtable = &DAT_142f06be0;
    return object;
}
}   // namespace f4m_1423ba930

// @f4 0x1423ba960
namespace f4m_1423ba960 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06c40[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ba960();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ba960()
{
    FUN_14205f840(this);
    vftable = DAT_142f06c40;
    return this;
}
}   // namespace f4m_1423ba960

// @f4 0x1423ba990
namespace f4m_1423ba990 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06e30[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ba990();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ba990()
{
    FUN_142166e80(this);
    vftable = DAT_142f06e30;
    return this;
}
}   // namespace f4m_1423ba990

// @f4 0x1423ba9c0
namespace f4m_1423ba9c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06db0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ba9c0();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ba9c0()
{
    FUN_142166ee0(this);
    vftable = DAT_142f06db0;
    return this;
}
}   // namespace f4m_1423ba9c0

// @f4 0x1423ba9f0
namespace f4m_1423ba9f0 {
extern "C" void FUN_142166f40(void* self);
extern "C" float DAT_142f06d10;

struct Cls_1423ba9f0 {
    void* vtable;
    uint8_t unk08[0x20];
    void* unk28;
    uint8_t unk30[0x10];
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
};

struct RefCounted_1423ba9f0 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" Cls_1423ba9f0* FUN_1423ba9f0(Cls_1423ba9f0* self)
{
    FUN_142166f40(self);
    self->vtable = &DAT_142f06d10;

    void* a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    void* p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk40 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk48 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk50 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk58 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk60 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk68 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk70 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    return self;
}
}   // namespace f4m_1423ba9f0

// @f4 0x1423bab00
namespace f4m_1423bab00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06e90[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bab00();
};
// Base class constructor.
void FUN_142216d90(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bab00()
{
    FUN_142216d90(this);
    vftable = DAT_142f06e90;
    return this;
}
}   // namespace f4m_1423bab00

// @f4 0x1423bab30
namespace f4m_1423bab30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06ef0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bab30();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bab30()
{
    FUN_14205f840(this);
    vftable = DAT_142f06ef0;
    return this;
}
}   // namespace f4m_1423bab30

// @f4 0x1423bab60
namespace f4m_1423bab60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f073e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bab60();
};
// Base class constructor.
void FUN_142216d90(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bab60()
{
    FUN_142216d90(this);
    vftable = DAT_142f073e0;
    return this;
}
}   // namespace f4m_1423bab60

// @f4 0x1423bab90
namespace f4m_1423bab90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07360[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bab90();
};
// Base class constructor.
void FUN_142216df0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bab90()
{
    FUN_142216df0(this);
    vftable = DAT_142f07360;
    return this;
}
}   // namespace f4m_1423bab90

// @f4 0x1423babc0
namespace f4m_1423babc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f072c0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423babc0();
};
// Base class constructor.
void FUN_142216e20(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423babc0()
{
    FUN_142216e20(this);
    vftable = DAT_142f072c0;
    return this;
}
}   // namespace f4m_1423babc0

// @f4 0x1423babf0
namespace f4m_1423babf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07260[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423babf0();
};
// Base class constructor.
void FUN_142216d90(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423babf0()
{
    FUN_142216d90(this);
    vftable = DAT_142f07260;
    return this;
}
}   // namespace f4m_1423babf0

// @f4 0x1423bac20
namespace f4m_1423bac20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f071e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bac20();
};
// Base class constructor.
void FUN_142216df0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bac20()
{
    FUN_142216df0(this);
    vftable = DAT_142f071e0;
    return this;
}
}   // namespace f4m_1423bac20

// @f4 0x1423bac50
namespace f4m_1423bac50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07140[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bac50();
};
// Base class constructor.
void FUN_142216e20(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bac50()
{
    FUN_142216e20(this);
    vftable = DAT_142f07140;
    return this;
}
}   // namespace f4m_1423bac50

// @f4 0x1423bac80
namespace f4m_1423bac80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07560[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bac80();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bac80()
{
    FUN_142166e80(this);
    vftable = DAT_142f07560;
    return this;
}
}   // namespace f4m_1423bac80

// @f4 0x1423bacb0
namespace f4m_1423bacb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f074e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bacb0();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bacb0()
{
    FUN_142166ee0(this);
    vftable = DAT_142f074e0;
    return this;
}
}   // namespace f4m_1423bacb0

// @f4 0x1423bace0
namespace f4m_1423bace0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned char u48;
};
void FUN_142166f40(Object* apThis);
extern void* DAT_142f07440[];

Object* FUN_1423bace0(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f07440;
	apThis->u48 = 0;
	apThis->u40 = 0x408f400000000000;
	return apThis;
}
}   // namespace f4m_1423bace0

// @f4 0x1423bad20
namespace f4m_1423bad20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07920[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bad20();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bad20()
{
    FUN_142166e80(this);
    vftable = DAT_142f07920;
    return this;
}
}   // namespace f4m_1423bad20

// @f4 0x1423bad50
namespace f4m_1423bad50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07980[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bad50();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bad50()
{
    FUN_14205f840(this);
    vftable = DAT_142f07980;
    return this;
}
}   // namespace f4m_1423bad50

// @f4 0x1423bad80
namespace f4m_1423bad80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f070e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bad80();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bad80()
{
    FUN_142166e80(this);
    vftable = DAT_142f070e0;
    return this;
}
}   // namespace f4m_1423bad80

// @f4 0x1423badb0
namespace f4m_1423badb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07060[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423badb0();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423badb0()
{
    FUN_142166ee0(this);
    vftable = DAT_142f07060;
    return this;
}
}   // namespace f4m_1423badb0

// @f4 0x1423bade0
namespace f4m_1423bade0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06fc0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bade0();
};
// Base class constructor.
void FUN_142166f40(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bade0()
{
    FUN_142166f40(this);
    vftable = DAT_142f06fc0;
    return this;
}
}   // namespace f4m_1423bade0

// @f4 0x1423bae40
namespace f4m_1423bae40 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void FUN_142081560(void* target, Object* object);
extern void FUN_1420c6790(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            FUN_1420c6790(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void FUN_1423bae40(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        FUN_142081560(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            FUN_1420c6790(held);
        }
    }
}
}   // namespace f4m_1423bae40

// @f4 0x1423baf20
namespace f4m_1423baf20 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1423baf20(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1423baf20

// @f4 0x1423baf90
namespace f4m_1423baf90 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1423baf90(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1423baf90
