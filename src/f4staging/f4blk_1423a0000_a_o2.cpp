// src/f4staging/f4blk_1423a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x1423aa0b0
namespace f4m_1423aa0b0 {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant;
void FUN_1420c6b30(Variant* v) throw();
void FUN_1420c6890(Variant* v) throw();

struct Variant
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant() : type(0), data(0) {}
    ~Variant()
    {
        const unsigned int flags = type;
        if ((int)(flags & 0x1F) > 9)
        {
            if ((char)(flags >> 9) & 1)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }
};

extern const char DAT_142f01060[];
void FUN_1420852c0(void* source, const char* name, Variant* out) throw();

void* FUN_1423aa0b0(void* self, void* source, unsigned __int64* out)
{
    Variant value;
    FUN_1420852c0(source, DAT_142f01060, &value);
    *out = value.aux;
    return self;
}
}   // namespace f4m_1423aa0b0

// @f4 0x1423aa130
namespace f4m_1423aa130 {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant_1423aa130;
void FUN_1420c6b30(Variant_1423aa130* v) throw();
void FUN_1420c6890(Variant_1423aa130* v) throw();

struct Variant_1423aa130
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant_1423aa130() : type(0), data(0) {}
    ~Variant_1423aa130()
    {
        const unsigned int flags = type;
        if ((int)(flags & 0x1F) > 9)
        {
            if ((char)(flags >> 9) & 1)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }
};

extern const char DAT_142f010c0[];
void FUN_1420852c0(void* source, const char* name, Variant_1423aa130* out) throw();

void* FUN_1423aa130(void* self, void* source, unsigned __int64* out)
{
    Variant_1423aa130 value;
    FUN_1420852c0(source, DAT_142f010c0, &value);
    *out = value.aux;
    return self;
}
}   // namespace f4m_1423aa130

// @f4 0x1423aa210
namespace f4m_1423aa210 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void FUN_142081560(void* target, HandleEntry* entry) throw();
void FUN_1420c6790(HandleEntry* entry);

struct TaggedHandle
{
    HandleEntry* entry;

    TaggedHandle(const TaggedHandle& other) : entry(other.entry) {}

    ~TaggedHandle()
    {
        HandleEntry* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry*)((char*)current - 1);
            } else {
                unsigned int count = current->refCount;
                if (count & 0x3FFFFF) {
                    current->refCount = count - 1;
                    FUN_1420c6790(current);
                }
            }
        }
    }
};

struct HandleSink
{
    HandleSink* FUN_1423aa210(void* target, TaggedHandle handle);
};

HandleSink* HandleSink::FUN_1423aa210(void* target, TaggedHandle handle)
{
    FUN_142081560(target, handle.entry);
    return this;
}
}   // namespace f4m_1423aa210

// @f4 0x1423aa280
namespace f4m_1423aa280 {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void FUN_1420c6790(GcObject* object);

struct ObjectReference
{
    uintptr_t taggedObject;

    void Release()
    {
        if (taggedObject)
        {
            if (taggedObject & 1)
            {
                taggedObject -= 1;
            }
            else
            {
                GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
                uint32_t state = object->referenceState;
                if (state & 0x3fffff)
                {
                    object->referenceState = state - 1;
                    FUN_1420c6790(object);
                }
            }
        }
    }
};

struct ScriptValue;
struct NativeCall;
void FUN_142081560(ScriptValue* result, ObjectReference object);

NativeCall* FUN_1423aa280(NativeCall* call, ScriptValue* result, ObjectReference* object)
{
    FUN_142081560(result, *object);
    object->Release();
    return call;
}
}   // namespace f4m_1423aa280

// @f4 0x1423aa2f0
namespace f4m_1423aa2f0 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry_1423aa2f0
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void FUN_142081560(void* target, HandleEntry_1423aa2f0* entry) throw();
void FUN_1420c6790(HandleEntry_1423aa2f0* entry);

struct TaggedHandle_1423aa2f0
{
    HandleEntry_1423aa2f0* entry;

    TaggedHandle_1423aa2f0(const TaggedHandle_1423aa2f0& other) : entry(other.entry) {}

    ~TaggedHandle_1423aa2f0()
    {
        HandleEntry_1423aa2f0* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry_1423aa2f0*)((char*)current - 1);
            } else {
                unsigned int count = current->refCount;
                if (count & 0x3FFFFF) {
                    current->refCount = count - 1;
                    FUN_1420c6790(current);
                }
            }
        }
    }
};

struct HandleSink_1423aa2f0
{
    HandleSink_1423aa2f0* FUN_1423aa2f0(void* target, TaggedHandle_1423aa2f0 handle);
};

HandleSink_1423aa2f0* HandleSink_1423aa2f0::FUN_1423aa2f0(void* target, TaggedHandle_1423aa2f0 handle)
{
    FUN_142081560(target, handle.entry);
    return this;
}
}   // namespace f4m_1423aa2f0

// @f4 0x1423aa680
namespace f4m_1423aa680 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char DAT_142ebcd38;
void FUN_1420852c0(uint64_t first, void* table, Result* result, uint64_t extra);
void FUN_1420c6890(Result* result);
void FUN_1420c6b30(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* FUN_1423aa680(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        FUN_1420852c0(first, &DAT_142ebcd38, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                FUN_1420c6b30(&result);
            } else {
                FUN_1420c6890(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_1423aa680

// @f4 0x1423aa710
namespace f4m_1423aa710 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char DAT_142f01060;
void FUN_1420852c0(uint64_t first, void* table, Result* result, uint64_t extra);
void FUN_1420c6890(Result* result);
void FUN_1420c6b30(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* FUN_1423aa710(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        FUN_1420852c0(first, &DAT_142f01060, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                FUN_1420c6b30(&result);
            } else {
                FUN_1420c6890(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_1423aa710

// @f4 0x1423aa7a0
namespace f4m_1423aa7a0 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char DAT_142f010c0;
void FUN_1420852c0(uint64_t first, void* table, Result* result, uint64_t extra);
void FUN_1420c6890(Result* result);
void FUN_1420c6b30(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* FUN_1423aa7a0(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        FUN_1420852c0(first, &DAT_142f010c0, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                FUN_1420c6b30(&result);
            } else {
                FUN_1420c6890(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_1423aa7a0

// @f4 0x1423aa830
namespace f4m_1423aa830 {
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
namespace fl {
class Array;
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

// A bool argument: Value::Convert2Boolean.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, bool& out)
{
    out = value.FUN_142086f10();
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
template UnboxArgV1<SPtr<Instances::fl::Array>, bool>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<bool>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423aa830

// @f4 0x1423aa870
namespace f4m_1423aa870 {
// An empty object passed by value to pick the registration's behaviour.
struct RegistrationTag {
    RegistrationTag() {}
    RegistrationTag(const RegistrationTag&) {}
};

// Where values are registered.
struct Registry {
    void FUN_142087060(RegistrationTag tag, uint32_t& value);
};

// Two pointers and a value, optionally registered with a registry when built.
struct Binding {
    Binding(void* owner, void* context, uint32_t registerIt, Registry* registry, const uint32_t& value);

    void* owner;
    void* context;
    void* unk10;
    uint32_t value;
};

Binding::Binding(void* owner, void* context, uint32_t registerIt, Registry* registry, const uint32_t& value)
    : owner(owner), context(context), unk10(0), value(value)
{
    if (registerIt) {
        registry->FUN_142087060(RegistrationTag(), this->value);
    }
}
}   // namespace f4m_1423aa870

// @f4 0x1423aa8f0
namespace f4m_1423aa8f0 {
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

namespace Instances {
namespace fl_text {
class TextFormat;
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
template UnboxArgV1<SPtr<Instances::fl_text::TextFormat>, long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423aa8f0

// @f4 0x1423aa940
namespace f4m_1423aa940 {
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

namespace Instances {
namespace fl_text {
class TextLineMetrics;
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
template UnboxArgV1<SPtr<Instances::fl_text::TextLineMetrics>, long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423aa940

// @f4 0x1423aa990
namespace f4m_1423aa990 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value {
public:
    bool Convert2Boolean() const;
    char reserved[32];
};

struct CountedThing {
    char reserved[0x18];
    unsigned int refCount;
};

struct StringManager {
    char reserved[0x208];
    CountedThing* object;
};

class VM {
public:
    char reserved[0x10];
    StringManager* stringManager;
};

template <typename T>
struct DefArgs1;

template <>
struct DefArgs1<bool> {
    bool _0;
};

template <typename T, typename U>
class UnboxArgV1 {
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, Value const* argv, DefArgs1<U> const& da);

    VM* vm;
    Value* result;
    CountedThing* thing;
    bool a0;
};

// src: PC_PDB_2019 0x1423aa990
template <typename T, typename U>
UnboxArgV1<T, U>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, Value const* argv,
                             DefArgs1<U> const& da)
{
    this->vm = &vm;
    this->result = &result;
    CountedThing* thing = reinterpret_cast<CountedThing*>(reinterpret_cast<char*>(vm.stringManager->object) + 0x40);
    this->thing = thing;
    ++thing->refCount;
    this->a0 = da._0;
    if (argc != 0)
        this->a0 = argv[0].Convert2Boolean();
}

template class UnboxArgV1<ASString, bool>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423aa990

// @f4 0x1423aa9e0
namespace f4m_1423aa9e0 {
extern "C" void FUN_142087060(void* context, void* scratch, uint32_t* value);

struct Result
{
    void* first;
    void* second;
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t value;
};

Result* FUN_1423aa9e0(Result* result, void* first, void* second, uint32_t flag, void* context, const uint32_t& source)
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
        FUN_142087060(context, &scratch, value);
    }
    return result;
}
}   // namespace f4m_1423aa9e0

// @f4 0x1423aaaf0
namespace f4m_1423aaaf0 {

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

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading(0)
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

    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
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

template class UnboxArgV2<long, long, const ASString&>;
}
}
}

// src: PC_PDB_2019 0x1423aaaf0
}   // namespace f4m_1423aaaf0

// @f4 0x1423aabd0
namespace f4m_1423aabd0 {
struct CallbackObject;

struct MovieContext {
    uint64_t movieState[21];
    bool suppressCallback;
};

struct ScriptValue {
    uint64_t valueState[4];
};

bool* FUN_1420872e0(const ScriptValue* value, bool* converted, double* number);

struct CallbackArguments {
    MovieContext* movie;
    CallbackObject* callback;
    uint32_t state;
    double first;
    double second;

    CallbackArguments* FUN_1423aabd0(MovieContext* context, CallbackObject* target,
                                    uint32_t argumentCount, const ScriptValue* arguments,
                                    const double* defaults);
};

CallbackArguments* CallbackArguments::FUN_1423aabd0(MovieContext* context, CallbackObject* target,
                                                   uint32_t argumentCount, const ScriptValue* arguments,
                                                   const double* defaults)
{
    movie = context;
    callback = target;
    state = 0;
    first = defaults[0];
    if (argumentCount > 0) {
        bool converted;
        FUN_1420872e0(arguments, &converted, &first);
    }

    second = defaults[1];
    if (!context->suppressCallback && argumentCount > 1) {
        bool converted;
        FUN_1420872e0(arguments + 1, &converted, &second);
    }
    return this;
}
}   // namespace f4m_1423aabd0

// @f4 0x1423aac60
namespace f4m_1423aac60 {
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

namespace Instances {
namespace fl_text {
class TextFormat;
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
template UnboxArgV2<SPtr<Instances::fl_text::TextFormat>, long, long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<long, long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423aac60

// @f4 0x1423aacf0
namespace f4m_1423aacf0 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct ASStringNode
{
    char pad[0x18];
    int RefCount;
};

struct StringBuiltins
{
    char pad[0x40];
    ASStringNode emptyNode;
};

class StringManager
{
public:
    char pad[0x208];
    StringBuiltins* Builtins;
};

class ASString
{
public:
    ASStringNode* pNode;
    ASString(ASStringNode& node) : pNode(&node) { ++node.RefCount; }
};

class VM
{
public:
    char pad00[0x10];
    StringManager* StringManagerRef;
    char pad18[0xa8 - 0x18];
    bool HandleException;       // 0xa8
};

class CheckResult { public: bool b; };

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    CheckResult Convert2Int32(long& v) const;
};

template <class T0, class T1> struct DefArgs1 { T1 _0; };
template <class T0, class T1> struct DefArgs2;
template <> struct DefArgs2<long, long> : DefArgs1<long, long> { long _1; };

template <class T0, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<T1, T1>& da)
        : vm(v), result(r), str(v.StringManagerRef->Builtins->emptyNode), a0(da._0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }
    VM& vm;
    Value& result;
    ASString str;
    T1 a0;
};

template <class T0, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<T0, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;
};

// src: PC_PDB_2019 0x1423aacf0
template <>
UnboxArgV2<ASString, long, long>::UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<long, long>& da)
    : UnboxArgV1<ASString, long>(vm, result, argc, argv, da), a1(da._1)
{
    if (!vm.HandleException && argc > 1)
        argv[1].Convert2Int32(a1);
}

}}}
}   // namespace f4m_1423aacf0

// @f4 0x1423aad90
namespace f4m_1423aad90 {
// FUN_1423aad90: initializes a value holder from two descriptor words.
// The name is unknown; the original is kept as the address-derived name.

struct ArgValues
{
    uint32_t first;
    uint32_t second;
};

struct ValueHolder
{
    void* source;
    void* context;
    bool resolved;
    unsigned char padding[7];
    uint32_t valueA;
    uint32_t reserved;
    uint32_t valueB;
};

struct SourceInfo
{
    unsigned char unused[0xa8];
    bool skipExtra;
};

extern "C" void FUN_142087060(void* object, bool* out, uint32_t* value);

ValueHolder* FUN_1423aad90(ValueHolder* holder, SourceInfo* source, void* context,
                           uint32_t mode, void* parser, ArgValues* values)
{
    holder->source = source;
    holder->context = context;
    holder->resolved = false;

    bool scratch;
    holder->valueA = values->first;
    if (mode != 0)
        FUN_142087060(parser, &scratch, &holder->valueA);

    holder->valueB = values->second;
    if (!source->skipExtra && mode > 1)
        FUN_142087060((unsigned char*)parser + 0x20, &scratch, &holder->valueB);

    return holder;
}
}   // namespace f4m_1423aad90

// @f4 0x1423aae20
namespace f4m_1423aae20 {
// A reference-counted object (count at +0x18).
struct CountedObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint32_t m_refCount;
};

void FUN_1421aca00(CountedObject* a_object);

// The object whose embedded counted part at +0x68 can replace the reference.
struct OwnerObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	CountedObject m_counted;
};

// A counted object whose owner is at +8.
struct OwnedCounted
{
	uint64_t m_unk00;
	OwnerObject* m_owner;
	uint64_t m_unk10;
	uint32_t m_refCount;
};

// The context the object is built in.
struct BuildContext
{
	uint64_t m_unk00;
	CountedObject* m_counted;
};

struct BuildSource;

// The typed descriptor inside the source.
struct SourceType
{
	uint32_t m_flags;
	uint32_t m_unk04;
	uint64_t m_unk08;
	uint64_t m_link;

	void FUN_142087920(BuildContext** a_context, CountedObject** a_target);
};

// What the object is built from.
struct BuildSource
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	SourceType m_type;
};

// The settings of the build.
struct BuildSettings
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	uint64_t m_unk68;
	uint64_t m_unk70;
	uint64_t m_unk78;
	uint64_t m_unk80;
	uint64_t m_unk88;
	uint64_t m_unk90;
	uint64_t m_unk98;
	uint64_t m_unka0;
	bool m_locked;
};

// The object being built.
struct BuiltObject_1423aae20
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	CountedObject* m_counted;

	void FUN_142243e00(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
	BuiltObject_1423aae20* FUN_1423aae20(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
};

BuiltObject_1423aae20* BuiltObject_1423aae20::FUN_1423aae20(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context)
{
	BuildContext* context = a_context;
	FUN_142243e00(a_settings, a_extra, a_level, a_source, context);
	m_counted = context->m_counted;
	++m_counted->m_refCount;
	if (!a_settings->m_locked && a_level > 2)
	{
		SourceType& type = a_source->m_type;
		uint32_t kind = type.m_flags & 0x1f;
		if ((kind - 12 <= 3 || kind == 10) && type.m_link == 0)
		{
			CountedObject* replacement = &((OwnedCounted*)m_counted)->m_owner->m_counted;
			++replacement->m_refCount;
			CountedObject* previous = m_counted;
			if (--previous->m_refCount == 0)
				FUN_1421aca00(previous);
			m_counted = replacement;
		}
		else
		{
			type.FUN_142087920(&a_context, &m_counted);
		}
	}
	return this;
}
}   // namespace f4m_1423aae20

// @f4 0x1423aaee0
namespace f4m_1423aaee0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    bool Convert2Boolean() const;
};

template <class T0, class T1> struct DefArgs2
{
    T0 _0;
    T1 _1;
};

template <class T0, class T1, class T2> struct DefArgs3 : public DefArgs2<T0, T1>
{
    T2 _2;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    char pad[0x20];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

// src: PC_PDB_2019 0x1423aaee0
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
}

template class UnboxArgV3<const Value, long, long, bool>;

}}}
}   // namespace f4m_1423aaee0

// @f4 0x1423aaf60
namespace f4m_1423aaf60 {
// Unboxes the third default argument (a TextFormat pointer's long fallback)
// for an ActionScript call: Scaleform::GFx::AS3::UnboxArgV3<F, S1, S2, S3>::UnboxArgV3<F, S1, S2, S3>. // src: PDB 1.10.155

// src: PDB 1.10.155
struct Value
{
    char data[0x20];
};

// src: PDB 1.10.155
struct DefArgs3
{
    char pad[0x10];
    long _2;
};

// src: PDB 1.10.155
struct VM
{
    char pad[0xa8];
    bool HandleException;
};

// src: PDB 1.10.155
struct UnboxArgV3
{
    char pad[0x20];
    long a2;
};

extern "C" void FUN_1423aaa20(UnboxArgV3* self, VM* vm, Value* result, unsigned int argc, const Value* argv, const DefArgs3* da);
extern "C" void FUN_142087060(const Value* value, bool* ok, long* outNum);

extern "C" UnboxArgV3* FUN_1423aaf60(UnboxArgV3* self, VM* vm, Value* result, unsigned int argc, const Value* argv, const DefArgs3* da)
{
    FUN_1423aaa20(self, vm, result, argc, argv, da);
    self->a2 = da->_2;
    if (!vm->HandleException && argc > 2)
    {
        bool ok;
        FUN_142087060(argv + 2, &ok, &self->a2);
    }
    return self;
}
}   // namespace f4m_1423aaf60

// @f4 0x1423aafe0
namespace f4m_1423aafe0 {
// The updated object: a byte-sized flag at offset 0x28.
struct ResultObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    bool updated;
};

// The source object: a byte-sized flag at offset 0xa8.
struct SourceObject {
    void* unk00;
    void* unk08;
    void* unk10;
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
    bool flag;
};

struct ExtraObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    BSSpinLock lock;
};

struct FlagObject {
    void* unk00;
    void* unk08;
    bool flag;
};

extern "C" {
void FUN_1423aaaf0(ResultObject* a, SourceObject* b, void* c, uint32_t d, ExtraObject* e, FlagObject* f);
bool FUN_142086f10(BSSpinLock* lock);
}

ResultObject* FUN_1423aafe0(ResultObject* a, SourceObject* b, void* c, uint32_t d, ExtraObject* e, FlagObject* f)
{
    FUN_1423aaaf0(a, b, c, d, e, f);
    a->updated = f->flag;
    if (!b->flag && d > 2)
        a->updated = FUN_142086f10(&e->lock);
    return a;
}
}   // namespace f4m_1423aafe0
