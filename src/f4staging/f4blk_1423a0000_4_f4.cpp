// src/f4staging/f4blk_1423a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423a4330
namespace f4m_1423a4330 {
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
    static const Value& GetUndefined();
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
namespace fl_text {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class StyleSheet : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_text::StyleSheet::*SSMethod)(Value&, const ASString&, const Value&);

extern "C" {
    extern SSMethod DAT_146591cb0;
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

// src: PC_PDB_2019 0x1423a4330
template <class T, int N, class R, class A1, class A2>
void ThunkFunc2<T, N, R, A1, A2>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.value.VObj);
    VM::StringMgrHolder* holder = vm.pHolder;
    DefArgs2 def(ASString(&holder->pStringManager->EmptyNode), Value(Value::GetUndefined()));
    UnboxArgV2<R, A1, A2> args(vm, result, argc, argv, def);
    if (!vm.IsException()) {
        (pThis->*DAT_146591cb0)(args.result, args.a1, args.a2);
    }
}

template void ThunkFunc2<Instances::fl_text::StyleSheet, 4, const Value, const ASString&, const Value&>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423a4330

// @f4 0x1423a4520
namespace f4m_1423a4520 {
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

extern void (*DAT_146592400)(char* base, void* data, Counted** target);
extern int DAT_146592408;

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
void FUN_1423a4520(void* unused, Source* source, Target* target, void* data, unsigned int count, Item* item)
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
        DAT_146592400(base + DAT_146592408, frame.data, &frame.counted);
    Release(frame.counted);
}
}   // namespace f4m_1423a4520

// @f4 0x1423a4700
namespace f4m_1423a4700 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

template <int Stat>
class RefCountBaseGC {
private:
    void ReleaseInternal() const;

public:
    uint64_t qHeader[4];
    mutable uint32_t RefCount;
    uint32_t Reserved;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffu;
    }
    void Release() const {
        uint32_t c = RefCount;
        if ((c & 0x3fffffu) != 0u) {
            RefCount = c - 1u;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1u) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1u);
            } else {
                pObject->Release();
            }
        }
    }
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
    static const Value& GetUndefined();
    void AssignUnsafe(Object* v);

    template <class T>
    void AssignUnsafeSPtr(const SPtr<T>& v) {
        SPtr<T> tmp(v);
        AssignUnsafe(tmp.pObject);
    }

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
};

class VM {
public:
    uint64_t qState[21];
    uint8_t bException;

    bool IsException() const { return bException != 0; }
};

namespace Instances {
namespace fl_text {
    class TextFormat : public Object {};
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class StyleSheet : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_text::StyleSheet::*SSMethod)(SPtr<Instances::fl_text::TextFormat>&, const Value&);

extern "C" {
    extern SSMethod DAT_146591cc0;
}

struct DefArgs1 {
    Value a1;
    DefArgs1(Value v1) : a1(v1) {}
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    R res;

    UnboxResult(VM& v, Value& r) : vm(v), result(r), res() {}
    ~UnboxResult() {
        if (!vm.IsException()) {
            result.AssignUnsafeSPtr(res);
        }
    }
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    const Value& a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1& def)
        : UnboxResult<R>(v, r), a1(argc > 0 ? argv[0] : def.a1) {}
};

template <class T, int N, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423a4700
template <class T, int N, class R, class A1>
void ThunkFunc1<T, N, R, A1>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.value.VObj);
    DefArgs1 def(Value::GetUndefined());
    UnboxArgV1<R, A1> args(vm, result, argc, argv, def);
    if (!vm.IsException()) {
        (pThis->*DAT_146591cc0)(args.res, args.a1);
    }
}

template void ThunkFunc1<Instances::fl_text::StyleSheet, 5, SPtr<Instances::fl_text::TextFormat>, const Value&>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423a4700

// @f4 0x1423a4a50
namespace f4m_1423a4a50 {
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
extern void (Instances::fl_text::TextFormat::*DAT_146592420)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 33, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(thisValue.GetObject());
    UnboxArgV1<Value, Value&> args;
    Value& a0 = args.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146592420)(result, a0);
    }
}

}
}
}
}   // namespace f4m_1423a4a50

// @f4 0x1423a4d60
namespace f4m_1423a4d60 {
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

extern void (*DAT_146592440)(char* base, void* data, Counted** target);
extern int DAT_146592448;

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
void FUN_1423a4d60(void* unused, Source* source, Target* target, void* data, unsigned int count, Item* item)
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
        DAT_146592440(base + DAT_146592448, frame.data, &frame.counted);
    Release(frame.counted);
}
}   // namespace f4m_1423a4d60

// @f4 0x1423a4f80
namespace f4m_1423a4f80 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f010c0;
extern void (*DAT_146591e10)(int64_t key, void* argument, void* value);
extern int DAT_146591e18;

struct Variant;
void FUN_1420c6890(Variant* variant);
void FUN_1420c6b30(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

void FUN_1420852c0(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void FUN_1423a4f80(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f010c0, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_146591e10(DAT_146591e18 + base, argument, value);
    }
}
}   // namespace f4m_1423a4f80
