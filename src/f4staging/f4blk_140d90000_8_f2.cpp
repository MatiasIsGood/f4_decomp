// src/f4staging/f4blk_140d90000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d984d0
namespace f4m_140d984d0 {
// The default value.  src: reasoned name
extern "C" float DAT_142c4cd98;

// The scale.  src: reasoned name
extern "C" float DAT_1437925d8;

// The sign mask used to negate.  src: reasoned name
extern "C" unsigned int DAT_142c49190[4];

// The sub-object.  src: reasoned name
struct Sub
{
    char pad000[0x274];
    float m_f274;   // 0x274
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x418];
    Sub* m_p418;   // 0x418
};

// Applies the value.  src: reasoned name
extern "C" float FUN_14040bf00(Self* self, float a2);

// Clamps the input to the scaled range and applies it.
// src: reasoned name
float FUN_140d984d0(Self* self, float x)
{
    float v;
    if (self->m_p418 != NULL)
        v = self->m_p418->m_f274;
    else
        v = DAT_142c4cd98;
    v *= DAT_1437925d8;

    float lo = -v;
    if (x > v)
        x = v;
    else if (x < lo)
        x = lo;

    return FUN_14040bf00(self, x);
}
}   // namespace f4m_140d984d0

// @f4 0x140d98520
namespace f4m_140d98520 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern float DAT_142c4cd98;
extern float DAT_1437925d8;

class TESObjectREFR
{
public:
    void SetAngleOnReferenceY(float angle);
};

struct Object
{
    uint8_t unknown000[0x274];
    float unknown274;
};

class Actor : public TESObjectREFR
{
public:
    void FUN_140d98520(float angle);

    uint8_t unknown000[0xc4];
    float unknown0c4;
    uint8_t unknown0c8[0x350];
    Object* unknown418;
};

void Actor::FUN_140d98520(float angle)
{
    Object* object = unknown418;
    angle += unknown0c4;
    float limit;
    if (object)
        limit = object->unknown274;
    else
        limit = DAT_142c4cd98;
    limit *= DAT_1437925d8;
    float negLimit = -limit;
    if (angle > limit)
        angle = limit;
    else if (angle < negLimit)
        angle = negLimit;
    SetAngleOnReferenceY(angle);
}
}   // namespace f4m_140d98520
