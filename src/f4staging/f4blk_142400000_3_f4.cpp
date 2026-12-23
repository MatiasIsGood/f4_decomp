// src/f4staging/f4blk_142400000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142403530
namespace f4m_142403530 {
// Garbage-collected script object; the low 22 bits of refCount are the count.
struct Object {
    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0)
            return;
        --refCount;
        FUN_1420c6790();
    }

    // Collects the object once its count has dropped to zero.
    void FUN_1420c6790();

    const void* const* vtable;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

// Strong reference; bit 0 of the pointer marks a reference that is not counted.
struct ObjectPtr {
    ObjectPtr(const ObjectPtr& other) : object(other.object)
    {
        if (object)
            object->AddRef();
    }
    ~ObjectPtr()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1))
            object->Release();
    }

    Object* object;
};

// Script value holding one object reference.
struct Value {
    // Makes the value refer to object (counted).
    void FUN_142081560(Object* object);

    uint32_t flags;
    uint32_t bonus;
    uint64_t unk08;
    Object* object;
    uint64_t unk18;
};

// Sets value to the object behind reference.
void FUN_142403530(Value* value, const ObjectPtr& reference)
{
    ObjectPtr held(reference);
    value->FUN_142081560(held.object);
}
}   // namespace f4m_142403530
