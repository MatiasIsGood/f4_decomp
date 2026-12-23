// src/f4staging/f4blk_1423c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423c7020
namespace f4m_1423c7020 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0aed0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c7020();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c7020()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0aed0;
    return this;
}
}   // namespace f4m_1423c7020

// @f4 0x1423c7050
namespace f4m_1423c7050 {
struct ListenerBase
{
    const void* dispatch;
    uint8_t listenerState[0x38];
};

struct Listener : ListenerBase
{
    void* source;
    void* target;
    void* callback;
    void* context;
};

extern const void* DAT_142f0ae30[];
void FUN_142166f40(ListenerBase* listener);

Listener* FUN_1423c7050(Listener* listener)
{
    FUN_142166f40(listener);
    listener->dispatch = DAT_142f0ae30;
    listener->source = 0;
    listener->target = 0;
    listener->callback = 0;
    listener->context = 0;
    return listener;
}
}   // namespace f4m_1423c7050

// @f4 0x1423c7160
namespace f4m_1423c7160 {
// Tagged reference: bit 0 set marks a non-refcounted reference; clear marks a heap
// object whose packed reference count lives at offset 0x20.
struct RefCounted {
    char reserved[0x20];
    uint32_t refCount;
};

struct FlagObj {
    char reserved[0xa8];
    uint8_t flag;
};

struct Manager {};

struct Owner {
    FlagObj* obj;         // +0x00
    Manager* manager;     // +0x08
    uintptr_t reference;  // +0x10
};

void FUN_142081560(Manager* mgr, uintptr_t ref);
void FUN_1420c6790(uintptr_t ref);

void FUN_1423c7160(Owner* self) {  // flagged: Q9
    if (self->obj->flag == 0) {
        Manager* mgr = self->manager;
        uintptr_t ref = self->reference;
        if (ref) {
            RefCounted* p = (RefCounted*)ref;
            p->refCount = (p->refCount + 1) & 0x8fbfffffu;
        }
        FUN_142081560(mgr, ref);
        if (ref) {
            if (!(ref & 1)) {
                RefCounted* p = (RefCounted*)ref;
                if (p->refCount & 0x3fffffu) {
                    p->refCount--;
                    FUN_1420c6790(ref);
                }
            }
        }
    }
    uintptr_t ref = self->reference;
    if (ref) {
        if (ref & 1) {
            self->reference = ref - 1;
            return;
        }
        RefCounted* p = (RefCounted*)ref;
        if (p->refCount & 0x3fffffu) {
            p->refCount--;
            FUN_1420c6790(ref);
        }
    }
}
}   // namespace f4m_1423c7160

// @f4 0x1423c7200
namespace f4m_1423c7200 {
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
void FUN_1423c7200(Holder* holder)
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
}   // namespace f4m_1423c7200

// @f4 0x1423c72a0
namespace f4m_1423c72a0 {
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
void FUN_1423c72a0(Holder* holder)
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
}   // namespace f4m_1423c72a0

// @f4 0x1423c7340
namespace f4m_1423c7340 {
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection> >::~UnboxArgV0
// src: PDB 1.10.155

// ActionScript value: type flags and a 16-byte payload. // src: PDB 1.10.155
struct Value
{
    unsigned int Flags; // +0x00
    int pad04;          // +0x04
    void* pad08;        // +0x08
    void* pad10;        // +0x10
};

// ActionScript virtual machine: HandleException is set while an ActionScript
// exception is pending and no result may be produced. // src: PDB 1.10.155
struct Vm
{
    char pad00[0xa8];
    bool HandleException; // +0xa8
};

// Garbage-collected ActionScript object: the reference count keeps the count in
// the low 22 bits and the collector state and flags above it. // src: PDB 1.10.155
struct GcObject
{
    void* pVtable;         // +0x00
    void* pCollector;      // +0x08
    void* pNext;           // +0x10
    void* pPrev;           // +0x18
    unsigned int RefCount; // +0x20
};

// Temporary reference the unboxing helper holds for one argument. // src: PDB 1.10.155
struct UnboxArgV0
{
    Vm* Vm;         // +0x00
    Value* Result;  // +0x08
    GcObject* r;    // +0x10
};

// src: PDB 1.10.155
void FUN_142081560(Value* pResult, GcObject* pObject);
// src: PDB 1.10.155
void FUN_1420c6790(GcObject* pObject);

enum
{
    Mask_RefCount = 0x3FFFFF,        // src: PDB 1.10.155
    Mask_AddRef = 0x8FBFFFFF         // src: PDB 1.10.155
};

// Stores the held reference into the result value, then drops the reference the
// helper owns.
void FUN_1423c7340(UnboxArgV0* self)
{
    if (!self->Vm->HandleException)
    {
        Value* pResult = self->Result;
        GcObject* pObject = self->r;
        if (pObject != nullptr)
            pObject->RefCount = (pObject->RefCount + 1) & Mask_AddRef;
        FUN_142081560(pResult, pObject);
        if (pObject != nullptr && ((uintptr_t)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & Mask_RefCount) != 0)
            {
                pObject->RefCount = refCount - 1;
                FUN_1420c6790(pObject);
            }
        }
    }

    GcObject* pStored = self->r;
    if (pStored != nullptr)
    {
        if ((uintptr_t)pStored & 1)
        {
            self->r = (GcObject*)((char*)pStored - 1);
        }
        else
        {
            unsigned int refCount = pStored->RefCount;
            if ((refCount & Mask_RefCount) != 0)
            {
                pStored->RefCount = refCount - 1;
                FUN_1420c6790(pStored);
            }
        }
    }
}
}   // namespace f4m_1423c7340

// @f4 0x1423c7450
namespace f4m_1423c7450 {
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
namespace fl_geom {
class Point;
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
UnboxArgV1<double, Instances::fl_geom::Point*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423c7450

// @f4 0x1423c7490
namespace f4m_1423c7490 {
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
namespace fl_geom {
class Vector3D;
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
UnboxArgV1<double, Instances::fl_geom::Vector3D*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423c7490

// @f4 0x1423c74d0
namespace f4m_1423c74d0 {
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
void FUN_1423c74d0(Holder* holder)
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
}   // namespace f4m_1423c74d0

// @f4 0x1423c7570
namespace f4m_1423c7570 {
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
void FUN_1423c7570(Holder* holder)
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
}   // namespace f4m_1423c7570

// @f4 0x1423c7610
namespace f4m_1423c7610 {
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
void FUN_1423c7610(Holder* holder)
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
}   // namespace f4m_1423c7610

// @f4 0x1423c76b0
namespace f4m_1423c76b0 {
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
void FUN_1423c76b0(Holder* holder)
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
}   // namespace f4m_1423c76b0

// @f4 0x1423c7750
namespace f4m_1423c7750 {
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

void FUN_1423c7750(TargetObject* target) {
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
}   // namespace f4m_1423c7750

// @f4 0x1423c7800
namespace f4m_1423c7800 {
struct Config_1423c7800
{
    char pad00[0xa8];
    uint8_t locked;         // 0xa8
};

struct Payload_1423c7800
{
    uint8_t value;
    uint64_t extra;
};

struct Dest_1423c7800
{
    uint32_t flags;         // 0x00
    char pad04[0x0c];
    Payload_1423c7800 payload;  // 0x10
};

struct Source_1423c7800
{
    Config_1423c7800* config;   // 0x00
    Dest_1423c7800* dest;       // 0x08
    uint8_t value;              // 0x10

    void FUN_1423c7800();
};

void Source_1423c7800::FUN_1423c7800()
{
    if (!config->locked)
    {
        Dest_1423c7800* d = dest;
        uint8_t v = value;
        d->flags = (d->flags & 0xffffffe1) | 1;   // mark set, clear kind bits
        Payload_1423c7800 p;
        p.value = v;
        d->payload = p;
    }
}
}   // namespace f4m_1423c7800

// @f4 0x1423c7840
namespace f4m_1423c7840 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c7840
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
    ValuePayload_1423c7840 payload;
};

struct SetBoolContext_1423c7840
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c7840 p;
    p.b = value;
    slot->payload = p;
}

void FUN_1423c7840(SetBoolContext_1423c7840* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c7840

// @f4 0x1423c7880
namespace f4m_1423c7880 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c7880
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
    ValuePayload_1423c7880 payload;
};

struct SetBoolContext_1423c7880
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c7880 p;
    p.b = value;
    slot->payload = p;
}

void FUN_1423c7880(SetBoolContext_1423c7880* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c7880

// @f4 0x1423c7900
namespace f4m_1423c7900 {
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
namespace fl_geom {
class Point;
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

template <class R, class A0>
inline UnboxArgV1<R, A0>::~UnboxArgV1()
{
}

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    ~UnboxArgV2();

    A1 a1;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV2<double, Instances::fl_geom::Point*, Instances::fl_geom::Point*>::~UnboxArgV2()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423c7900

// @f4 0x1423c7940
namespace f4m_1423c7940 {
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
namespace fl_geom {
class Vector3D;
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

template <class R, class A0>
inline UnboxArgV1<R, A0>::~UnboxArgV1()
{
}

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    ~UnboxArgV2();

    A1 a1;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV2<double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>::~UnboxArgV2()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423c7940

// @f4 0x1423c79b0
namespace f4m_1423c79b0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c79b0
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
    ValuePayload_1423c79b0 payload;
};

struct SetBoolContext_1423c79b0
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c79b0 p;
    p.b = value;
    slot->payload = p;
}

void FUN_1423c79b0(SetBoolContext_1423c79b0* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c79b0

// @f4 0x1423c79f0
namespace f4m_1423c79f0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c79f0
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
    ValuePayload_1423c79f0 payload;
};

struct SetBoolContext_1423c79f0
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c79f0 p;
    p.b = value;
    slot->payload = p;
}

void FUN_1423c79f0(SetBoolContext_1423c79f0* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c79f0

// @f4 0x1423c7a30
namespace f4m_1423c7a30 {
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *,Scaleform::GFx::ASString const &>::~UnboxArgV2  // src: PDB 1.10.155

namespace Scaleform {
    namespace GFx {
        struct ASStringNode {
            const char* pData;
            void* pManager;
            ASStringNode* pNext;
            uint32_t refCount;
            uint32_t hashFlags;
            uint32_t size;
        };

        struct ASString {
            ASStringNode* pNode;
        };

        namespace AS3 {
            struct VM {
                char pad00[0xa8];
                bool HandleException;
            };

            struct Value {
                union V1U {
                    bool VBool;
                    uint64_t pad;
                };

                union V2U {
                    void* VObj;
                    uint64_t pad;
                };

                struct VStruct {
                    V1U _1;
                    V2U _2;
                };

                union VU {
                    long double VNumber;
                    VStruct VS;
                };

                uint32_t Flags;
                char pad04[4];
                void* Bonus;
                VU value;
            };

            struct UnboxArgV2 {
                VM* Vm;
                Value* Result;
                bool r;
                char pad11[7];
                void* a0;
                ASString a1;
            };
        }
    }
}

extern void FUN_1421aca00(Scaleform::GFx::ASStringNode* pNode);

void FUN_1423c7a30(Scaleform::GFx::AS3::UnboxArgV2* thisPtr)
{
    Scaleform::GFx::ASStringNode* pNode = thisPtr->a1.pNode;
    if (--pNode->refCount == 0)
        FUN_1421aca00(pNode);

    if (!thisPtr->Vm->HandleException)
    {
        Scaleform::GFx::AS3::Value* result = thisPtr->Result;
        bool r = thisPtr->r;
        result->Flags = (result->Flags & 0xFFFFFFE1) | 1;
        Scaleform::GFx::AS3::Value::VStruct vs;
        vs._1.VBool = r;
        result->value.VS = vs;
    }
}
}   // namespace f4m_1423c7a30

// @f4 0x1423c7ad0
namespace f4m_1423c7ad0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c7ad0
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
    ValuePayload_1423c7ad0 payload;
};

struct SetBoolContext_1423c7ad0
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c7ad0 p;
    p.b = value;
    slot->payload = p;
}

void FUN_1423c7ad0(SetBoolContext_1423c7ad0* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c7ad0

// @f4 0x1423c7b10
namespace f4m_1423c7b10 {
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
void FUN_1423c7b10(HandleOwner* object) {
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
}   // namespace f4m_1423c7b10

// @f4 0x1423c7b90
namespace f4m_1423c7b90 {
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
void FUN_1423c7b90(HandleOwner* object) {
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
}   // namespace f4m_1423c7b90

// @f4 0x1423c7c10
namespace f4m_1423c7c10 {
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
void FUN_1423c7c10(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            return FUN_14206e3c0(object);
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    return FUN_14206e3c0(object);
}
}   // namespace f4m_1423c7c10

// @f4 0x1423c7c90
namespace f4m_1423c7c90 {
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
void FUN_1423c7c90(HandleOwner* object) {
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
}   // namespace f4m_1423c7c90

// @f4 0x1423c7d10
namespace f4m_1423c7d10 {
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
void FUN_1423c7d10(HandleOwner* object) {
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
}   // namespace f4m_1423c7d10

// @f4 0x1423c7da0
namespace f4m_1423c7da0 {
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
void FUN_1423c7da0(HandleOwner* object) {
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
}   // namespace f4m_1423c7da0

// @f4 0x1423c7e20
namespace f4m_1423c7e20 {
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
void FUN_1423c7e20(HandleOwner* object) {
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
}   // namespace f4m_1423c7e20

// @f4 0x1423c7ea0
namespace f4m_1423c7ea0 {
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
void FUN_1423c7ea0(HandleOwner* object) {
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
}   // namespace f4m_1423c7ea0

// @f4 0x1423c7f00
namespace f4m_1423c7f00 {
extern "C" void FUN_1420c6790(void* self);
extern "C" void FUN_14206bcd0(void* self);

struct Cls_1423c7f00 {
    uint8_t unk00[0x50];
    void* unk50;
    void* unk58;
    void* unk60;
};

extern "C" void FUN_1423c7f00(Cls_1423c7f00* self)
{
    void* p60 = self->unk60;
    if (p60 != nullptr) {
        if ((reinterpret_cast<uintptr_t>(p60) & 1) != 0) {
            self->unk60 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p60) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p60) + 0x20);
            if ((v & 0x3fffff) != 0) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p60) + 0x20) = v - 1;
                FUN_1420c6790(p60);
            }
        }
    }
    void* p58 = self->unk58;
    if (p58 != nullptr) {
        if ((reinterpret_cast<uintptr_t>(p58) & 1) != 0) {
            self->unk58 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p58) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p58) + 0x20);
            if ((v & 0x3fffff) != 0) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p58) + 0x20) = v - 1;
                FUN_1420c6790(p58);
            }
        }
    }
    void* p50 = self->unk50;
    if (p50 != nullptr) {
        if ((reinterpret_cast<uintptr_t>(p50) & 1) != 0) {
            self->unk50 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p50) - 1);
            FUN_14206bcd0(self);
            return;
        }
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p50) + 0x20);
        if ((v & 0x3fffff) != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p50) + 0x20) = v - 1;
            FUN_1420c6790(p50);
        }
    }
    FUN_14206bcd0(self);
}
}   // namespace f4m_1423c7f00
