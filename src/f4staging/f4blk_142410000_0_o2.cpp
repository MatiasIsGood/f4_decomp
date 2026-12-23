// src/f4staging/f4blk_142410000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142410030
namespace f4m_142410030 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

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

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, unsigned long>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142410030

// @f4 0x142410070
namespace f4m_142410070 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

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

namespace Instances {
namespace fl_display {
class DisplayObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, Instances::fl_display::DisplayObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142410070

// @f4 0x1424100b0
namespace f4m_1424100b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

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

namespace Instances {
namespace fl_display {
class InteractiveObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, Instances::fl_display::InteractiveObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1424100b0

// @f4 0x1424100f0
namespace f4m_1424100f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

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

namespace Instances {
namespace fl_text {
class TextField;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, Instances::fl_text::TextField*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1424100f0

// @f4 0x142410130
namespace f4m_142410130 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(double value) : VNumber(value) {}

        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetNumber(double v)
    {
        SetKind(kNumber);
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

namespace Instances {
namespace fl_display {
class DisplayObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetNumber(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<double, Instances::fl_display::DisplayObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142410130

// @f4 0x142410170
namespace f4m_142410170 {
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
void FUN_142410170(Holder* holder)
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
}   // namespace f4m_142410170

// @f4 0x142410210
namespace f4m_142410210 {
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
void FUN_142410210(Holder* holder)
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
}   // namespace f4m_142410210

// @f4 0x1424102b0
namespace f4m_1424102b0 {
struct RefCounted {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

struct SharedCounter {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t count;
};

struct VtableObject {
    uint8_t leadingBytes[0xa8];
    uint8_t flag_a8;
};

struct TargetObject {
    VtableObject* vtableObject;
    uint64_t field_08;
    RefCounted* refObject;
    SharedCounter* counter;
};

void FUN_1421aca00(SharedCounter* counter);
void FUN_142081560(uint64_t arg1, RefCounted* refObject);
void FUN_1420c6790(RefCounted* refObject);

void FUN_1424102b0(TargetObject* target) {
    SharedCounter* counter = target->counter;
    counter->count -= 1;
    if (counter->count == 0) {
        FUN_1421aca00(counter);
    }

    VtableObject* vtableObject = target->vtableObject;
    if (vtableObject->flag_a8 == 0) {
        uint64_t arg1 = target->field_08;
        RefCounted* refObject = target->refObject;
        if (refObject) {
            refObject->refCountAndFlags = (refObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        FUN_142081560(arg1, refObject);
        if (refObject) {
            if (!(reinterpret_cast<uintptr_t>(refObject) & 1)) {
                uint32_t count = refObject->refCountAndFlags;
                if (count & 0x3fffff) {
                    refObject->refCountAndFlags = count - 1;
                    FUN_1420c6790(refObject);
                }
            }
        }
    }

    RefCounted* refObject = target->refObject;
    if (refObject) {
        if (reinterpret_cast<uintptr_t>(refObject) & 1) {
            target->refObject = reinterpret_cast<RefCounted*>(reinterpret_cast<uintptr_t>(refObject) - 1);
        } else {
            uint32_t count = refObject->refCountAndFlags;
            if (count & 0x3fffff) {
                refObject->refCountAndFlags = count - 1;
                FUN_1420c6790(refObject);
            }
        }
    }
}
}   // namespace f4m_1424102b0

// @f4 0x142410360
namespace f4m_142410360 {
struct Resource_142410360
{
    uint8_t  unk00[0x20];
    uint32_t refCount; // 0x20, low 22 bits count references
};

void FUN_1420c6790(Resource_142410360* resource) throw(); // notifies a released reference

// A counted reference held for the duration of a call.
struct ResourceRef_142410360
{
    ResourceRef_142410360(Resource_142410360* resource) : resource(resource)
    {
        if (resource)
        {
            resource->refCount = (resource->refCount + 1) & 0x8FBFFFFF;
        }
    }
    ~ResourceRef_142410360()
    {
        if (resource && !(reinterpret_cast<uintptr_t>(resource) & 1))
        {
            uint32_t count = resource->refCount;
            if (count & 0x3FFFFF)
            {
                resource->refCount = count - 1;
                FUN_1420c6790(resource);
            }
        }
    }

    Resource_142410360* resource;
};

struct Target_142410360;

void FUN_142081560(Target_142410360* target, Resource_142410360* resource) throw(); // hands the resource over

struct Settings_142410360
{
    uint8_t unk00[0xA8];
    bool    disabled; // 0xA8
};

struct Binding_142410360
{
    void FUN_142410360();

    Settings_142410360* settings; // 0x00
    Target_142410360*   target;   // 0x08
    // 0x10: a resource pointer, or a tagged value when the low bit is set
    Resource_142410360* resource;
};

// Hands the resource to the target unless disabled, then lets go of it.
void Binding_142410360::FUN_142410360()
{
    if (!settings->disabled)
    {
        Target_142410360* t = target;
        ResourceRef_142410360 held(resource);
        FUN_142081560(t, held.resource);
    }
    Resource_142410360* r = resource;
    if (r)
    {
        if (reinterpret_cast<uintptr_t>(r) & 1)
        {
            resource = reinterpret_cast<Resource_142410360*>(reinterpret_cast<uintptr_t>(r) - 1);
        }
        else
        {
            uint32_t count = r->refCount;
            if (count & 0x3FFFFF)
            {
                r->refCount = count - 1;
                FUN_1420c6790(r);
            }
        }
    }
}
}   // namespace f4m_142410360

// @f4 0x142410400
namespace f4m_142410400 {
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
void FUN_142410400(Holder* holder)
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
}   // namespace f4m_142410400

// @f4 0x1424104a0
namespace f4m_1424104a0 {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void FUN_142081480(void* object, Counter** counter);
void FUN_1421aca00(Counter* counter);

void FUN_1424104a0(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        FUN_142081480(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        FUN_1421aca00(counter);
    }
}
}   // namespace f4m_1424104a0

// @f4 0x1424104e0
namespace f4m_1424104e0 {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void FUN_142081480(void* object, Counter** counter);
void FUN_1421aca00(Counter* counter);

void FUN_1424104e0(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        FUN_142081480(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        FUN_1421aca00(counter);
    }
}
}   // namespace f4m_1424104e0

// @f4 0x142410520
namespace f4m_142410520 {
struct Payload_142410520
{
    explicit Payload_142410520(uint8_t v) { value = v; }
    uint8_t value;
    uint8_t rest[15];
};

struct Target_142410520
{
    uint32_t flags;             // 0x00
    char pad04[0x0c];
    Payload_142410520 payload;  // 0x10
};

struct Owner_142410520
{
    char pad00[0xa8];
    bool disabled;              // 0xa8
};

struct Functor_142410520
{
    void FUN_142410520() const;

    Owner_142410520* owner;     // 0x00
    Target_142410520* target;   // 0x08
    uint8_t value;              // 0x10
};

void Functor_142410520::FUN_142410520() const
{
    if (!owner->disabled)
    {
        Target_142410520* t = target;
        uint8_t v = value;
        uint32_t f = t->flags;
        t->flags = (f & ~0x1eu) | 1;
        Payload_142410520 data(v);
        t->payload = data;
    }
}
}   // namespace f4m_142410520

// @f4 0x142410560
namespace f4m_142410560 {
struct MovieState
{
    uint8_t state[0xa8];
    bool callbackSuppressed;
};

union ValuePayload
{
    bool boolean;
    uint64_t words[2];

    explicit ValuePayload(bool value) : boolean(value) {}
};

struct MovieValue
{
    uint32_t type;
    void* objectInterface;
    ValuePayload payload;

};

inline void SetBoolean(bool value, MovieValue* result)
{
    result->type = (result->type & ~0x1fu) | 1u;
    result->payload = ValuePayload(value);
}

struct CallbackContext
{
    const MovieState* movie;
    MovieValue* result;
    bool value;
};

void FUN_142410560(const CallbackContext* context)
{
    if (!context->movie->callbackSuppressed)
    {
        SetBoolean(context->value, context->result);
    }
}
}   // namespace f4m_142410560

// @f4 0x1424105a0
namespace f4m_1424105a0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1424105a0
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload_1424105a0 payload;
};

struct SetBoolContext_1424105a0
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1424105a0 p;
    p.b = value;
    slot->payload = p;
}

void FUN_1424105a0(SetBoolContext_1424105a0* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1424105a0

// @f4 0x142410700
namespace f4m_142410700 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_142410700
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload_142410700 payload;
};

struct SetBoolContext_142410700
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_142410700 p;
    p.b = value;
    slot->payload = p;
}

void FUN_142410700(SetBoolContext_142410700* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_142410700

// @f4 0x142410740
namespace f4m_142410740 {
struct Counted_142410740
{
    char pad[0x18];
    int refCount;
};

struct Pair_142410740
{
    char pad[0x18];
    Counted_142410740* first;
    Counted_142410740* second;
};

void FUN_1421aca00(Counted_142410740* obj);

void FUN_142410740(Pair_142410740* self)
{
    Counted_142410740* b = self->second;
    if (--b->refCount == 0)
        FUN_1421aca00(b);
    Counted_142410740* a = self->first;
    if (--a->refCount == 0)
        FUN_1421aca00(a);
}
}   // namespace f4m_142410740

// @f4 0x142410800
namespace f4m_142410800 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_142410800(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_142410800

// @f4 0x142410870
namespace f4m_142410870 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_142410870(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_142410870

// @f4 0x1424108e0
namespace f4m_1424108e0 {
// Shared node whose low 22 bits of flags count references.
struct SharedNode
{
    uint8_t headerData[0x20];
    uint32_t flags;  // 0x20
};

// Owner of a tagged reference: an odd value is an inline count, an even one points at a SharedNode.
struct TaggedOwner
{
    uint8_t headerData[0xc8];
    uintptr_t reference;  // 0xc8
};

void FUN_1420c6790(SharedNode* node);
void FUN_14206e3c0(TaggedOwner* owner);

// Drops one reference (inline count or shared node), then finishes the release of the owner.
void FUN_1424108e0(TaggedOwner* owner)
{
    uintptr_t reference = owner->reference;
    if (reference)
    {
        if (reference & 1)
        {
            owner->reference = reference - 1;
        }
        else
        {
            SharedNode* node = reinterpret_cast<SharedNode*>(reference);
            if (node->flags & 0x3fffff)
            {
                --node->flags;
                FUN_1420c6790(node);
            }
        }
    }
    FUN_14206e3c0(owner);
}
}   // namespace f4m_1424108e0

// @f4 0x142410950
namespace f4m_142410950 {
uint64_t FUN_142219050(uint64_t);
uint64_t FUN_1420c6790(uint64_t);

uint64_t FUN_142410950(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x68) = value1 - 0x1;
            return FUN_142219050(arg1);
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            FUN_1420c6790(value1);
            return FUN_142219050(arg1);
        }
        return FUN_142219050(arg1);
    }
    return FUN_142219050(arg1);
}
}   // namespace f4m_142410950

// @f4 0x1424109a0
namespace f4m_1424109a0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1424109a0(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1424109a0

// @f4 0x142410a10
namespace f4m_142410a10 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_142410a10(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_142410a10

// @f4 0x142410a70
namespace f4m_142410a70 {
struct ScriptValue {
    uint32_t flags;
    void* weakReference;
    uint64_t payload;
    uint64_t extra;
};

struct ScriptObject;
extern void FUN_14206bcd0(ScriptObject*);
extern void FUN_1420c6b30(ScriptValue*);
extern void FUN_1420c6890(ScriptValue*);

inline void ReleaseValue(ScriptValue& value)
{
    const uint32_t flags = value.flags;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if ((static_cast<uint8_t>(flags >> 9) & 1) ? true : false)
            FUN_1420c6b30(&value);
        else
            FUN_1420c6890(&value);
    }
}

static inline ScriptValue& Property(ScriptObject* object, size_t index)
{
    return *reinterpret_cast<ScriptValue*>(reinterpret_cast<char*>(object) + 0x50 + index * sizeof(ScriptValue));
}
void FUN_142410a70(ScriptObject* object)
{

    ReleaseValue(Property(object, 28));
    ReleaseValue(Property(object, 27));
    ReleaseValue(Property(object, 26));
    ReleaseValue(Property(object, 25));
    ReleaseValue(Property(object, 24));
    ReleaseValue(Property(object, 23));
    ReleaseValue(Property(object, 22));
    ReleaseValue(Property(object, 21));
    ReleaseValue(Property(object, 20));
    ReleaseValue(Property(object, 19));
    ReleaseValue(Property(object, 18));
    ReleaseValue(Property(object, 17));
    ReleaseValue(Property(object, 16));
    ReleaseValue(Property(object, 15));
    ReleaseValue(Property(object, 14));
    ReleaseValue(Property(object, 13));
    ReleaseValue(Property(object, 12));
    ReleaseValue(Property(object, 11));
    ReleaseValue(Property(object, 10));
    ReleaseValue(Property(object, 9));
    ReleaseValue(Property(object, 8));
    ReleaseValue(Property(object, 7));
    ReleaseValue(Property(object, 6));
    ReleaseValue(Property(object, 5));
    ReleaseValue(Property(object, 4));
    ReleaseValue(Property(object, 3));
    ReleaseValue(Property(object, 2));
    ReleaseValue(Property(object, 1));
    ReleaseValue(Property(object, 0));
    FUN_14206bcd0(object);
}
}   // namespace f4m_142410a70

// @f4 0x142410ee0
namespace f4m_142410ee0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_142410ee0(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_142410ee0

// @f4 0x142410f70
namespace f4m_142410f70 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_142410f70(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_142410f70

// @f4 0x142410ff0
namespace f4m_142410ff0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_142410ff0(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_142410ff0
