// src/f4staging/f4blk_142450000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424591e0
namespace f4m_1424591e0 {
struct Obj_1424591e0
{
    char pad00[0x130];
    void* field130;     // 0x130
};

void* FUN_1424591e0(Obj_1424591e0* self)
{
    if (!self)
        return 0;
    return self->field130;
}
}   // namespace f4m_1424591e0

// @f4 0x1424591f0
namespace f4m_1424591f0 {
struct FUN_1424591f0_Object
{
    uint8_t unk000[0x130];
    void*   value; // 0x130
};

// Reasoned: sets the value at 0x130 when there is an object.
void FUN_1424591f0(FUN_1424591f0_Object* object, void* value)
{
    if (object)
        object->value = value;
}
}   // namespace f4m_1424591f0

// @f4 0x1424599c0
namespace f4m_1424599c0 {
int FUN_1424597e0(void* buffer, uint64_t bufferSize, uint32_t* outValue, uint64_t* outIndex);

uint32_t FUN_1424599c0(uint8_t* buffer, uint64_t bufferSize)
{
    uint32_t value = 0;
    uint64_t index = 0;

    if (FUN_1424597e0(buffer, bufferSize, &value, &index))
    {
        if (index == bufferSize || buffer[index] == 0)
            return value;
    }

    return 0;
}
}   // namespace f4m_1424599c0
