// src/f4staging/f4blk_1409c0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409c0fd0
namespace f4m_1409c0fd0 {
struct FloatPair
{
    float x;
    float y;
};

struct StoredData
{
    uint8_t unknown000[0xc];
    FloatPair field00c;
    FloatPair field014;
};

struct Target
{
    uint8_t unknown000[0x2c];
    int field02c;
    uint8_t unknown030[0x28];
    StoredData* field058;
};

extern float DAT_145c08fd8;
extern float DAT_145c08fdc;

void FUN_1409c0fd0(Target* object, const FloatPair& value)
{
    if (DAT_145c08fd8 == object->field058->field00c.x &&
        DAT_145c08fdc == object->field058->field00c.y &&
        DAT_145c08fd8 == object->field058->field014.x &&
        DAT_145c08fdc == object->field058->field014.y &&
        !(DAT_145c08fd8 == value.x && DAT_145c08fdc == value.y))
    {
        object->field02c = 0x7fffffff;
    }
    object->field058->field00c = value;
    object->field058->field014 = value;
}
}   // namespace f4m_1409c0fd0
