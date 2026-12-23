// src/f4staging/f4blk_140d80000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d82860
namespace f4m_140d82860 {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Result0
{
	char pad00[0x24];
	unsigned char u24;
};

Result0* FUN_140e2a710(unsigned __int64);

unsigned char FUN_140d82860(Object* apThis)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	Result0* r0 = FUN_140e2a710(v0);
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u24 == 0x18)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140d82860

// @f4 0x140d828a0
namespace f4m_140d828a0 {
struct InnerStruct
{
    uint8_t unk00[0x20];
    InnerStruct* next;
};

struct TargetStruct
{
    uint8_t unk00[0x24];
    uint8_t unk24;
};

struct OuterStruct
{
    uint8_t unk00[0x300];
    InnerStruct* inner;
};

extern "C" bool FUN_140d828a0(OuterStruct* self)
{
    InnerStruct* inner = self->inner;
    if (inner != nullptr)
    {
        TargetStruct* target = (TargetStruct*)inner->next;
        if (target != nullptr)
        {
            if (target->unk24 == 0x15)
            {
                return true;
            }
        }
    }

    return false;
}
}   // namespace f4m_140d828a0

// @f4 0x140d828d0
namespace f4m_140d828d0 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e2ae10(Part* part);

// Passes the part on when there is one.
void FUN_140d828d0(Owner* owner)
{
    if (owner->part)
        FUN_140e2ae10(owner->part);
}
}   // namespace f4m_140d828d0
