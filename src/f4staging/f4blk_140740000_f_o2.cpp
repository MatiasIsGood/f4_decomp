// src/f4staging/f4blk_140740000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14074fa40
namespace f4m_14074fa40 {
// Handles the object returned by the sub-object's accessor.
// src: reasoned name
extern "C" void FUN_14074f610(void* object, int32_t type);

// Adds a value to the set stored at 0x80.
// src: reasoned name
extern "C" void FUN_1407514d0(void* set, void** value);

// The embedded sub-object whose vtable lives at 0x20.
// src: reasoned name
class SubObject {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void* Acquire(int32_t type);  // 0x10
};

// The owner: a sub-object at 0x20 and a collection at 0x80.
// src: reasoned name
struct Owner {
    uint8_t pad00[0x20];
    SubObject sub;      // 0x20
    uint8_t pad28[0x58];
    uint8_t set80[1];   // 0x80
};

// Acquires a value from the sub-object and registers it with the collection.
// src: reasoned name
void Owner_AcquireAndRegister(Owner* self, int32_t type)
{
    void* value = self->sub.Acquire(type);
    if (value != NULL) {
        FUN_14074f610(self, type);
        FUN_1407514d0(self->set80, &value);
    }
}
}   // namespace f4m_14074fa40
