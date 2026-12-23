// src/f4staging/f4blk_1423a0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423a7380
namespace f4m_1423a7380 {
struct Counted_1423a7380
{
    char pad00[0x18];
    int32_t count;      // 0x18
};

struct Inner_1423a7380
{
    char pad00[0x208];
    char* storage;      // 0x208
};

struct Ctx_1423a7380
{
    char pad00[0x10];
    Inner_1423a7380* inner;     // 0x10
    char pad18[0x90];
    uint8_t skip;               // 0xa8
};

struct Target_1423a7380
{
    char pad00[0x10];
    char* base;                 // 0x10
};

struct Guard_1423a7380;

void FUN_1421aca00(Counted_1423a7380* obj) throw();
bool FUN_142086f10(void* arg) throw();
void FUN_142081480(void* arg, Counted_1423a7380** guard) throw();

extern int32_t DAT_146592488;
extern void (*DAT_146592480)(char* where, Counted_1423a7380** guard, bool flag) throw();

struct Scope_1423a7380
{
    Ctx_1423a7380* ctx;
    void* arg;
    Counted_1423a7380* obj;
    bool flag;

    Scope_1423a7380(Ctx_1423a7380* c, void* a) throw() : ctx(c), arg(a)
    {
        obj = (Counted_1423a7380*)(ctx->inner->storage + 0x40);
        ++obj->count;
    }
    ~Scope_1423a7380() throw()
    {
        if (!ctx->skip)
            FUN_142081480(arg, &obj);
        Counted_1423a7380* p = obj;
        if (--p->count == 0)
            FUN_1421aca00(p);
    }
};

void FUN_1423a7380(void* unused, Ctx_1423a7380* ctx, Target_1423a7380* target, void* arg, uint32_t count, void* extra)
{
    char* where = target->base;
    Scope_1423a7380 scope(ctx, arg);
    bool flag = false;
    scope.flag = flag;
    if (count > 0)
    {
        flag = FUN_142086f10(extra);
        scope.flag = flag;
    }
    if (!ctx->skip)
        DAT_146592480(where + DAT_146592488, &scope.obj, flag);
}
}   // namespace f4m_1423a7380

// @f4 0x1423a7430
namespace f4m_1423a7430 {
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
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142087060(long& result) const;

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}

        int32_t VInt;
        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetSInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            argv[0].FUN_142087060(a0);
        }
    }

    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*DAT_146592170)(long& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 74, long, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<long, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146592170)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423a7430

// @f4 0x1423a74f0
namespace f4m_1423a74f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& FUN_1420ae1d0();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            FUN_14207db50();
        } else {
            FUN_14207dae0();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_14207db50();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void FUN_14207dae0();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::FUN_1420ae1d0()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*DAT_1465922a0)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 9, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(thisValue.GetObject());
    UnboxArgV1<Value, Value&> args;
    Value& a0 = args.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_1465922a0)(result, a0);
    }
}

}
}
}
}   // namespace f4m_1423a74f0

// @f4 0x1423a7880
namespace f4m_1423a7880 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t qData0;
    uint64_t qData1;
    uint64_t qData2;
    uint32_t RefCount;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        ++pNode->RefCount;
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;

    ASString CreateEmptyString() {
        return ASString(&EmptyNode);
    }
};

namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value {
public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t qFields;
    void* pObj;
    uint64_t qExtra;

    CheckResult Convert2Int32(long& result) const;
    bool Convert2Boolean() const;
    void AssignUnsafe(const ASString& v);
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
namespace fl_text {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class TextSnapshot : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_text::TextSnapshot::*TS3Method)(ASString&, long, long, bool);

extern "C" {
    extern TS3Method DAT_146592490;
}

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    ASString res;

    UnboxResult(VM& v, Value& r) : vm(v), result(r), res(vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxResult() {
        if (!vm.IsException()) {
            result.AssignUnsafe(res);
        }
    }
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    long a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxResult<R>(v, r), a1(0) {
        if (argc > 0) {
            argv[0].Convert2Int32(a1);
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    long a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxArgV1<R, A1>(v, r, argc, argv), a2(0) {
        if (!v.IsException() && argc > 1) {
            argv[1].Convert2Int32(a2);
        }
    }
};

template <class R, class A1, class A2, class A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    bool a3;

    UnboxArgV3(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxArgV2<R, A1, A2>(v, r, argc, argv), a3(false) {
        if (!v.IsException() && argc > 2) {
            a3 = argv[2].Convert2Boolean();
        }
    }
};

template <class T, int N, class R, class A1, class A2, class A3>
struct ThunkFunc3 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423a7880
template <class T, int N, class R, class A1, class A2, class A3>
void ThunkFunc3<T, N, R, A1, A2, A3>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.pObj);
    UnboxArgV3<R, A1, A2, A3> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (pThis->*DAT_146592490)(args.res, args.a1, args.a2, args.a3);
    }
}

template void ThunkFunc3<Instances::fl_text::TextSnapshot, 4, ASString, long, long, bool>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423a7880

// @f4 0x1423a7b80
namespace f4m_1423a7b80 {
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
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142087060(long& result) const;

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}

        int32_t VInt;
        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetSInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            argv[0].FUN_142087060(a0);
        }
    }

    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*DAT_146592190)(long& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 76, long, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<long, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146592190)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423a7b80

// @f4 0x1423a7c40
namespace f4m_1423a7c40 {
class ASObject
{
public:
    uint8_t unk00[0x20];
    uint32_t refCount;  // 20

    void FUN_1420c6790();

    void AddRef()
    {
        ++refCount;
        refCount &= 0x8fbfffff;
    }
    void Release()
    {
        if ((refCount & 0x3fffff) != 0) {
            --refCount;
            FUN_1420c6790();
        }
    }
};

template <class T>
class SPtr
{
public:
    T* object;

    SPtr() : object(0) {}
    SPtr(const SPtr& other) : object(other.object)
    {
        if (object)
            object->AddRef();
    }
    ~SPtr()
    {
        if (object) {
            if ((reinterpret_cast<uintptr_t>(object) & 1) == 0)
                object->Release();
        }
    }
};

class CheckResult
{
public:
    CheckResult(bool value) : result(value) {}
    bool result;
};

class InstanceBase0
{
public:
    void* unk00;
};

class InstanceBase1
{
public:
    void* unk00;
};

class Instance : public InstanceBase0, public InstanceBase1
{
};

class Value
{
public:
    uint32_t flags;      // 00
    uint32_t unk04;      // 04
    void* bonus;         // 08
    Instance* object;    // 10
    void* unk18;         // 18

    CheckResult FUN_142087060(uint32_t& out) const;
    void FUN_142081560(ASObject* value);

    void Pick(const SPtr<ASObject>& value) { SPtr<ASObject> held(value); FUN_142081560(held.object); }
};

class VM
{
public:
    uint8_t unk00[0xa8];
    bool exceptionPending;  // A8

    bool IsException() const { return exceptionPending; }
};

class ThunkInfo;

extern void (Instance::*DAT_1465924a0)(SPtr<ASObject>& result, uint32_t first, uint32_t second);

struct ThunkArgs0
{
    VM& vm;
    Value& result;
    SPtr<ASObject> r;

    ThunkArgs0(VM& machine, Value& out) : vm(machine), result(out) {}
    ~ThunkArgs0()
    {
        if (!vm.IsException())
            result.Pick(r);
    }
};

struct ThunkArgs1 : ThunkArgs0
{
    uint32_t a0;

    ThunkArgs1(VM& machine, Value& out, unsigned argc, const Value* argv) : ThunkArgs0(machine, out), a0(0)
    {
        if (argc > 0)
            argv[0].FUN_142087060(a0);
    }
};

struct ThunkArgs2 : ThunkArgs1
{
    uint32_t a1;

    ThunkArgs2(VM& machine, Value& out, unsigned argc, const Value* argv) : ThunkArgs1(machine, out, argc, argv), a1(0)
    {
        if (!machine.IsException() && argc > 1)
            argv[1].FUN_142087060(a1);
    }
};

void FUN_1423a7c40(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    Instance* object = self.object;
    ThunkArgs2 args(vm, result, argc, argv);
    if (!vm.IsException())
        (object->*DAT_1465924a0)(args.r, args.a0, args.a1);
}
}   // namespace f4m_1423a7c40

// @f4 0x1423a7d80
namespace f4m_1423a7d80 {
struct Parent;

struct Counted {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    Counted counted;
};

struct Holder {
    char field_00[0x40];
    Counted counted;
};

struct Source {
    char field_00[0x10];
    struct Inner* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct Inner {
    char field_00[0x208];
    Holder* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Item {
    unsigned int flags;
    char field_04[0xc];
    void* link;
};

void FUN_1421aca00(Counted* object);
void FUN_142087920(Item* item, unsigned int* count, Counted** target);

extern void (*DAT_1465922c0)(char* base, void* data, Counted** target);
extern int DAT_1465922c8;

inline void Release(Counted* object)
{
    if (--object->count == 0)
        FUN_1421aca00(object);
}

struct Ref {
    Counted* object;
    Ref(Counted* value) : object(value)
    {
        if (++object->count == 0)
            FUN_1421aca00(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    Source* source;
    void* data;
    Counted* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void FUN_1423a7d80(void* unused, Source* source, Target* target, void* data, unsigned int count, Item* item)
{
    char* base = target->base;
    Ref guard(&source->inner->holder->counted);
    Frame frame = { source, data, guard.object };
    ++frame.counted->count;
    if (count > 0) {
        unsigned int kind = item->flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && item->link == 0) {
            Counted* replacement = &frame.counted->parent->counted;
            ++replacement->count;
            Release(frame.counted);
            frame.counted = replacement;
        } else {
            FUN_142087920(item, &count, &frame.counted);
        }
    }
    if (source->suppress == 0)
        DAT_1465922c0(base + DAT_1465922c8, frame.data, &frame.counted);
    Release(frame.counted);
}
}   // namespace f4m_1423a7d80

// @f4 0x1423a7ef0
namespace f4m_1423a7ef0 {
extern void (*DAT_1465921a0)(void* self, void* out, long a0);
extern int DAT_1465921a8;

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

class CheckResult { public: bool b; };

class Value
{
public:
    void AssignUnsafe(const ASString& s) throw();
    CheckResult Convert2Int32(long& v) const throw();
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

namespace Instances { namespace fl_text { class TextField; } }

template <class Obj, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct UnboxArgV1_ASString_long
{
    UnboxArgV1_ASString_long(VM& v, Value& res, unsigned argc, const Value* argv) throw()
        : vm(&v), result(&res), r(&vm->StringManagerRef->builtins->node), a0(0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }
    VM* vm;
    Value* result;
    ASString r;
    long a0;
};

// src: PC_PDB_2019 0x1423a7ef0
template <>
void ThunkFunc1<Instances::fl_text::TextField, 77, ASString, long>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    void* self = obj.object;
    UnboxArgV1_ASString_long a(vm, result, argc, args);
    if (!vm.HandleException)
        DAT_1465921a0((char*)self + DAT_1465921a8, &a.r, a.a0);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}
}   // namespace f4m_1423a7ef0

// @f4 0x1423a7fa0
namespace f4m_1423a7fa0 {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
    double POSITIVE_INFINITY();
}

namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

struct ValueUnion {
    union {
        double VNumber;
        void* VObj;
    };
    double Extra;
};

class Value {
public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t qFields;
    ValueUnion value;

    CheckResult Convert2Number(double& result) const;

    void AssignUnsafe(double v) {
        ValueUnion vu;
        vu.VNumber = v;
        Flags = (Flags & 0xffffffe4u) | 4u;
        value = vu;
    }
};

class VM {
public:
    uint64_t qState[21];
    uint8_t bException;

    bool IsException() const { return bException != 0; }
};

namespace Instances {
namespace fl_text {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class TextSnapshot : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_text::TextSnapshot::*TSMethod)(double&, double, double, double);

extern "C" {
    extern TSMethod DAT_1465924b0;
}

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    double res;

    UnboxResult(VM& v, Value& r) : vm(v), result(r), res(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxResult() {
        if (!vm.IsException()) {
            result.AssignUnsafe(res);
        }
    }
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    double a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, double def1)
        : UnboxResult<R>(v, r), a1(def1) {
        if (argc > 0) {
            argv[0].Convert2Number(a1);
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    double a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, double def1, double def2)
        : UnboxArgV1<R, A1>(v, r, argc, argv, def1), a2(def2) {
        if (!v.IsException() && argc > 1) {
            argv[1].Convert2Number(a2);
        }
    }
};

template <class R, class A1, class A2, class A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    double a3;

    UnboxArgV3(VM& v, Value& r, unsigned int argc, const Value* argv, double def1, double def2)
        : UnboxArgV2<R, A1, A2>(v, r, argc, argv, def1, def2), a3(0.0) {
        if (!v.IsException() && argc > 2) {
            argv[2].Convert2Number(a3);
        }
    }
};

template <class T, int N, class R, class A1, class A2, class A3>
struct ThunkFunc3 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423a7fa0
template <class T, int N, class R, class A1, class A2, class A3>
void ThunkFunc3<T, N, R, A1, A2, A3>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.value.VObj);
    UnboxArgV3<R, A1, A2, A3> args(vm, result, argc, argv, NumberUtil::POSITIVE_INFINITY(), NumberUtil::POSITIVE_INFINITY());
    if (!vm.IsException()) {
        (pThis->*DAT_1465924b0)(args.res, args.a1, args.a2, args.a3);
    }
}

template void ThunkFunc3<Instances::fl_text::TextSnapshot, 6, double, double, double, double>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423a7fa0
