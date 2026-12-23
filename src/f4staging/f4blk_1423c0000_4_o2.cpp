// src/f4staging/f4blk_1423c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423c4570
namespace f4m_1423c4570 {
// FUN_1423c4570: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c4570 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423c4570 a_pred);

void FUN_1423c4570(void* a_first, void* a_last, Less_1423c4570 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c4570

// @f4 0x1423c4580
namespace f4m_1423c4580 {
// FUN_1423c4580: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c4580 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423c4580 a_pred);

void FUN_1423c4580(void* a_first, void* a_last, Less_1423c4580 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c4580

// @f4 0x1423c4590
namespace f4m_1423c4590 {
// FUN_1423c4590: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c4590 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423c4590 a_pred);

void FUN_1423c4590(void* a_first, void* a_last, Less_1423c4590 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c4590

// @f4 0x1423c45a0
namespace f4m_1423c45a0 {
// FUN_1423c45a0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c45a0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423c45a0 a_pred);

void FUN_1423c45a0(void* a_first, void* a_last, Less_1423c45a0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c45a0

// @f4 0x1423c45b0
namespace f4m_1423c45b0 {
// Sets a handle's payload pointer and the value that goes with it.
void FUN_1420be0d0(void* handle, void* value);

// The pointer a payload record carries; the whole record is passed by value.
struct HandlePayload
{
    void* pointer;  // 0x00
};

// Rebinds a handle to the payload record and value it is given.
void FUN_1423c45b0(HandlePayload payload, void* value)
{
    FUN_1420be0d0(payload.pointer, value);
}
}   // namespace f4m_1423c45b0

// @f4 0x1423c45c0
namespace f4m_1423c45c0 {
// FUN_1423c45c0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c45c0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423c45c0 a_pred);

void FUN_1423c45c0(void* a_first, void* a_last, Less_1423c45c0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c45c0

// @f4 0x1423c45d0
namespace f4m_1423c45d0 {
// FUN_1423c45d0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c45d0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423c45d0 a_pred);

void FUN_1423c45d0(void* a_first, void* a_last, Less_1423c45d0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c45d0

// @f4 0x1423c45e0
namespace f4m_1423c45e0 {
// FUN_1423c45e0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c45e0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423c45e0 a_pred);

void FUN_1423c45e0(void* a_first, void* a_last, Less_1423c45e0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c45e0

// @f4 0x1423c45f0
namespace f4m_1423c45f0 {

struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void FUN_1420852c0(void* a, void* descriptor, Result* out, uint64_t key);
extern void FUN_1420c6b30(Result* r);
extern void FUN_1420c6890(Result* r);
extern char DAT_142f0a700;

void FUN_1423c45f0(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    FUN_1420852c0(a, &DAT_142f0a700, &result, e + ((uint64_t)b << 5));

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
}   // namespace f4m_1423c45f0

// @f4 0x1423c4660
namespace f4m_1423c4660 {
// A 32-byte script value: flags (the kind in the low five bits), a spare word, and the value itself.
struct Value {
    // The kinds of value; kinds above KIND_LAST_PLAIN hold a reference.
    enum Kind { KIND_LAST_PLAIN = 9 };

    Value() throw() : flags(0), bonus(0) {}
    ~Value() throw()
    {
        if (GetKind() > KIND_LAST_PLAIN) {
            if (IsWeakRef()) {
                FUN_1420c6b30();
            } else {
                FUN_1420c6890();
            }
        }
    }

    Kind GetKind() const throw() { return static_cast<Kind>(flags & 0x1F); }
    // Whether the reference held is a weak one.
    bool IsWeakRef() const throw() { return (flags >> 9) & 1; }

    void FUN_1420c6b30() throw();
    void FUN_1420c6890() throw();

    uint32_t flags;
    void* bonus;
    void* object;
    void* extra;
};

struct TypeTraits;
extern TypeTraits DAT_142f08d58;

struct ScriptObject {
    void FUN_1420852c0(TypeTraits* traits, Value* result, const Value* source) throw();
    void FUN_1423c4660(uint32_t index, void** object, uint32_t argCount, const Value* args);
};

// Reads the argument at `index`, when the call has that many, as an object of the fixed type and stores it in
// `object`.
void ScriptObject::FUN_1423c4660(uint32_t index, void** object, uint32_t argCount, const Value* args)
{
    if (argCount > index) {
        Value converted;
        FUN_1420852c0(&DAT_142f08d58, &converted, &args[index]);
        *object = converted.object;
    }
}
}   // namespace f4m_1423c4660

// @f4 0x1423c46d0
namespace f4m_1423c46d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
void FUN_1420c6890(Value* value) throw();  // ReleaseInternal
void FUN_1420c6b30(Value* value) throw();  // ReleaseWeakRef

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, bonus, value)
class Value
{
public:
    Value() : flags(0), bonus(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9)
        {
            if (IsWeakRef())
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }

    union
    {
        uint32_t flags;  // 00
        struct
        {
            uint32_t kind : 5;
            uint32_t unknown : 4;
            uint32_t weakRef : 1;
        };
    };
    bool IsWeakRef() const { return weakRef != 0; }

    void* bonus;     // 08
    void* value;     // 10
};

class Object;
extern const char DAT_142f0a700[];

void FUN_1420852c0(Object* object, const char* name, Value& result) throw();

struct ObjectSlot
{
    ObjectSlot& FUN_1423c46d0(Object* object, void** result);
};

ObjectSlot& ObjectSlot::FUN_1423c46d0(Object* object, void** result)
{
    Value value;
    FUN_1420852c0(object, DAT_142f0a700, value);
    *result = value.value;
    return *this;
}

}}}
}   // namespace f4m_1423c46d0

// @f4 0x1423c4750
namespace f4m_1423c4750 {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant_1423c4750;
void FUN_1420c6b30(Variant_1423c4750* v) throw();
void FUN_1420c6890(Variant_1423c4750* v) throw();

struct Variant_1423c4750
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant_1423c4750() : type(0), data(0) {}
    ~Variant_1423c4750()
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

extern const char DAT_142f08d58[];
void FUN_1420852c0(void* source, const char* name, Variant_1423c4750* out) throw();

void* FUN_1423c4750(void* self, void* source, unsigned __int64* out)
{
    Variant_1423c4750 value;
    FUN_1420852c0(source, DAT_142f08d58, &value);
    *out = value.aux;
    return self;
}
}   // namespace f4m_1423c4750

// @f4 0x1423c47d0
namespace f4m_1423c47d0 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry_1423c47d0
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void FUN_142081560(void* target, HandleEntry_1423c47d0* entry) throw();
void FUN_1420c6790(HandleEntry_1423c47d0* entry);

struct TaggedHandle_1423c47d0
{
    HandleEntry_1423c47d0* entry;

    TaggedHandle_1423c47d0(const TaggedHandle_1423c47d0& other) : entry(other.entry) {}

    ~TaggedHandle_1423c47d0()
    {
        HandleEntry_1423c47d0* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry_1423c47d0*)((char*)current - 1);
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

struct HandleSink_1423c47d0
{
    HandleSink_1423c47d0* FUN_1423c47d0(void* target, TaggedHandle_1423c47d0 handle);
};

HandleSink_1423c47d0* HandleSink_1423c47d0::FUN_1423c47d0(void* target, TaggedHandle_1423c47d0 handle)
{
    FUN_142081560(target, handle.entry);
    return this;
}
}   // namespace f4m_1423c47d0

// @f4 0x1423c4840
namespace f4m_1423c4840 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry_1423c4840
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void FUN_142081560(void* target, HandleEntry_1423c4840* entry) throw();
void FUN_1420c6790(HandleEntry_1423c4840* entry);

struct TaggedHandle_1423c4840
{
    HandleEntry_1423c4840* entry;

    TaggedHandle_1423c4840(const TaggedHandle_1423c4840& other) : entry(other.entry) {}

    ~TaggedHandle_1423c4840()
    {
        HandleEntry_1423c4840* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry_1423c4840*)((char*)current - 1);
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

struct HandleSink_1423c4840
{
    HandleSink_1423c4840* FUN_1423c4840(void* target, TaggedHandle_1423c4840 handle);
};

HandleSink_1423c4840* HandleSink_1423c4840::FUN_1423c4840(void* target, TaggedHandle_1423c4840 handle)
{
    FUN_142081560(target, handle.entry);
    return this;
}
}   // namespace f4m_1423c4840

// @f4 0x1423c48b0
namespace f4m_1423c48b0 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry_1423c48b0
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void FUN_142081560(void* target, HandleEntry_1423c48b0* entry) throw();
void FUN_1420c6790(HandleEntry_1423c48b0* entry);

struct TaggedHandle_1423c48b0
{
    HandleEntry_1423c48b0* entry;

    TaggedHandle_1423c48b0(const TaggedHandle_1423c48b0& other) : entry(other.entry) {}

    ~TaggedHandle_1423c48b0()
    {
        HandleEntry_1423c48b0* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry_1423c48b0*)((char*)current - 1);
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

struct HandleSink_1423c48b0
{
    HandleSink_1423c48b0* FUN_1423c48b0(void* target, TaggedHandle_1423c48b0 handle);
};

HandleSink_1423c48b0* HandleSink_1423c48b0::FUN_1423c48b0(void* target, TaggedHandle_1423c48b0 handle)
{
    FUN_142081560(target, handle.entry);
    return this;
}
}   // namespace f4m_1423c48b0

// @f4 0x1423c4920
namespace f4m_1423c4920 {
struct GcObject {
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

extern void FUN_1420c6790(GcObject* object);

struct GcPointer {
    uintptr_t taggedObject;

    void Release() {
        if (taggedObject) {
            if (taggedObject & 1) {
                --taggedObject;
            } else {
                GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
                if (object->referenceState & 0x3fffff) {
                    --object->referenceState;
                    FUN_1420c6790(object);
                }
            }
        }
    }
};

struct ScriptValue;
struct ScriptBinding;

extern void FUN_142081560(ScriptValue* value, GcPointer object);

ScriptBinding* FUN_1423c4920(ScriptBinding* binding, ScriptValue* value, GcPointer* object) {
    FUN_142081560(value, *object);
    object->Release();
    return binding;
}
}   // namespace f4m_1423c4920

// @f4 0x1423c4c70
namespace f4m_1423c4c70 {
void FUN_1423cb0b0(void* apThis);

void* FUN_1423c4c70(void* apThis)
{
	FUN_1423cb0b0(apThis);
	return apThis;
}
}   // namespace f4m_1423c4c70

// @f4 0x1423c4de0
namespace f4m_1423c4de0 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);

uint64_t FUN_1423c4de0(uint64_t arg1)
{
    FUN_142936d38(arg1, 0, 0x80);
    *reinterpret_cast<uint64_t*>(arg1) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = 0x3ff0000000000000ULL;
    return arg1;
}
}   // namespace f4m_1423c4de0
