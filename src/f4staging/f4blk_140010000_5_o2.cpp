// src/f4staging/f4blk_140010000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400151e0
namespace f4m_1400151e0 {
struct Subobject128 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual float Slot5();
};

struct Object;
typedef bool (*ObjectPredicate)(Object*);

struct Object {
    ObjectPredicate* vtable;
    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1B[0x10D];
    Subobject128 subobject;
    uint8_t pad130[0x1D0];
    void* state;
};

struct Reference {
    uint8_t pad00[0xF8];
    Object* baseForm;
};

struct Arguments {
    Object** source;
    Reference* target;
};

extern "C" {
extern float DAT_142c4b1b8;
extern void* DAT_145aa4388;
Object* FUN_140eb5ce0(void* manager);
void FUN_140e79e10(void* state);
}

void FUN_1400151e0(void*, const Arguments* args)
{
    Object* form = args->target->baseForm;
    Object* target = form->formType == 0x41 ? form : 0;
    if (target) {
        Object* source = *args->source;
        if (source->state) {
            if (target->subobject.Slot5() > DAT_142c4b1b8 ||
                source->vtable[0xFE](source) ||
                target->vtable[0xFE](target) ||
                FUN_140eb5ce0(DAT_145aa4388) == source) {
                FUN_140e79e10(source->state);
            }
        }
    }
}
}   // namespace f4m_1400151e0
