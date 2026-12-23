// src/f4staging/f4blk_142460000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142460c20
namespace f4m_142460c20 {
struct FunctionState142460c20
{
    char pad0000[0x158];
    uint32_t flags;
    char pad015C[0x158];
    uint32_t secondCode;
    uint32_t firstCode;
};

void FUN_142460c20(FunctionState142460c20* obj, uint32_t first, uint32_t second)
{
    if (!obj)
        return;

    if (first == 0xFFFFFFFF || first == 0xFFFE7960) {
        obj->flags |= 0x1000;
        first = 0x35B60;
    } else {
        if (first == 0xFFFFFFFE || first == 0xFFFF3CB0)
            first = 0x250AC;
    }

    if (second == 0xFFFFFFFF || second == 0xFFFE7960) {
        obj->flags |= 0x1000;
        second = 0xB18F;
    } else {
        if (second == 0xFFFFFFFE || second == 0xFFFF3CB0)
            second = 0x10175;
    }

    obj->secondCode = second;
    obj->firstCode = first;
}
}   // namespace f4m_142460c20

// @f4 0x142460db0
namespace f4m_142460db0 {
struct ObjectState_142460db0
{
    uint8_t pad00[0x158];
    uint32_t flagsA; 
    uint32_t flagsB; 
};

void FUN_142460db0(ObjectState_142460db0* state)
{
    if (state != 0) {
        state->flagsB |= 0x2001000;
        state->flagsA &= 0xffffffbf;
    }
}
}   // namespace f4m_142460db0

// @f4 0x142460dd0
namespace f4m_142460dd0 {
struct ObjectState_142460dd0
{
    uint8_t pad00[0x158];
    uint32_t flagsA; 
    uint32_t flagsB; 
};

void FUN_142460dd0(ObjectState_142460dd0* state)
{
    if (state != 0) {
        state->flagsB |= 0x2001000;
        state->flagsA &= 0xffffffbf;
    }
}
}   // namespace f4m_142460dd0

// @f4 0x142460df0
namespace f4m_142460df0 {
// The object whose flags are updated.  src: reasoned name
struct FlagObject
{
    uint8_t m_auGap00[0x158];
    uint32_t m_uField158;  // 0x158
    uint32_t m_uField15c;  // 0x15c
};

// src: reasoned name — sets the line flag and clears the other.
void FUN_142460df0(FlagObject* self)
{
    if (self)
    {
        self->m_uField15c |= 0x1000;
        self->m_uField158 &= ~0x40;
    }
}
}   // namespace f4m_142460df0

// @f4 0x142460e10
namespace f4m_142460e10 {
struct Object;

struct Object
{
	char pad00[0x158];
	unsigned int u158;
	unsigned int u15c;
};



void FUN_142460e10(Object* apThis)
{
	apThis->u15c = apThis->u15c | 0x2001000;
	apThis->u158 = apThis->u158 & 0xffffffbf;
}
}   // namespace f4m_142460e10

// @f4 0x142460e30
namespace f4m_142460e30 {
void FUN_142460e30(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x15c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x15c) | 0x2001200);
        *reinterpret_cast<uint32_t*>(arg1 + 0x158) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x158) & 0xffffffbfu);
        *reinterpret_cast<uint32_t*>(arg1 + 0x158) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x158) | 0x4000);
    }
}
}   // namespace f4m_142460e30

// @f4 0x142460e60
namespace f4m_142460e60 {
struct FlaggedObject
{
    uint8_t pad000[0x158];
    uint32_t flags;       // 0x158
    uint32_t extraFlags;  // 0x15c
};

// Sets bits 12 and 14 of the extra flags and clears bit 6 of the flags.
void FUN_142460e60(FlaggedObject* object)
{
    if (object)
    {
        object->extraFlags |= 0x5000;
        object->flags &= ~0x40u;
    }
}
}   // namespace f4m_142460e60
