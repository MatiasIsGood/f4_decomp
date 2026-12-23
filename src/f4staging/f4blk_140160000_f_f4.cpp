// src/f4staging/f4blk_140160000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x14016ff00
namespace f4m_14016ff00 {
// The engine's interned string; its copy constructor lives in the shared
// symbol map.  src: reasoned name (shared symbol map)
class BSFixedString {
public:
    void* data;  // +0x00
    BSFixedString(const BSFixedString& aOther);
};

// A reference counted object whose count is its first field.  src: reasoned name
struct RefCountedObject {
    volatile long refCount;  // +0x00
};

// A pointer that adds a reference when copied.  src: reasoned name
struct RefPointer {
    RefCountedObject* object;  // +0x00

    RefPointer(const RefPointer& aOther)
    {
        object = aOther.object;
        if (aOther.object)
            _InterlockedIncrement(&aOther.object->refCount);
    }
};

// What the initializer fills in.  src: reasoned name
struct InitTarget {
    BSFixedString name;   // +0x00
    RefPointer pointer;   // +0x08
    void* value;          // +0x10

    InitTarget(void* aValue, const BSFixedString& aName, const RefPointer& aPointer)
        : name(aName), pointer(aPointer), value(aValue)
    {
    }
};

// Constructs the target in place from a value, a name and a shared pointer.
// src: reasoned name
void InitTarget_Construct(InitTarget* self, void* value, const BSFixedString& name, const RefPointer& pointer)
{
    new (self) InitTarget(value, name, pointer);
}
}   // namespace f4m_14016ff00
