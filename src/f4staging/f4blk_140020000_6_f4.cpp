// src/f4staging/f4blk_140020000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1400263f0
namespace f4m_1400263f0 {
// Stand-in for the engine string type: the function uses its copy constructor.
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);

private:
    const char* m_data;
};

// One 16-byte array slot: string + pointer.
struct Slot_1400263f0
{
    BSFixedString name; // +0x00
    void* field08;      // +0x08
};

// Source element: string + two pointers.
struct Element_1400263f0
{
    BSFixedString name; // +0x00
    void* field08;      // +0x08
    void* field10;      // +0x10
};

// Container: 16-byte slots at +0, parallel pointer array at +0x40
// (addressed one past the index, as in the original).
struct Container_1400263f0
{
    Slot_1400263f0 slots[4]; // +0x00..+0x3f
    void* parallel[5];       // +0x40
};

void FUN_1400263f0(Container_1400263f0* self, unsigned int index,
                   const Element_1400263f0* src)
{
    if (&self->slots[index] != 0)
    {
        Slot_1400263f0* slot = &self->slots[index];
        new (&slot->name) BSFixedString(src->name);
        slot->field08 = src->field08;
    }

    self->parallel[index + 1] = src->field10;
}
}   // namespace f4m_1400263f0
