// src/f4staging/f4blk_140bc0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140bc4b60
namespace f4m_140bc4b60 {
// FUN_140bc4b60: asks the manager at DAT_145aa4388 (its interface at +0x58) for a float about the given object
// and reports whether that value is zero (within 0.0001).
// src: reasoned (name unknown)

struct Subject_140bc4b60;

struct ValueSource_140bc4b60 {
    virtual void  Unk00();
    virtual float Unk01(Subject_140bc4b60* a_subject);  // 08
};

struct Manager_140bc4b60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    ValueSource_140bc4b60 source;  // 58
};

extern Manager_140bc4b60* DAT_145aa4388;
bool FUN_140bc4b60(Subject_140bc4b60* a_subject)
{
    return fabsf(DAT_145aa4388->source.Unk01(a_subject)) <= 0.0001f;
}
}   // namespace f4m_140bc4b60

// @f4 0x140bc4c00
namespace f4m_140bc4c00 {
struct Source {
    uint8_t unknown000[0x1d0];
    uint64_t unknown1d0;
};

struct Interface {
    virtual void unknown000();
    virtual float unknown008(uint64_t value);
};

struct Object {
    uint8_t unknown000[0x58];
    Interface unknown058;
};

extern Object* DAT_145aa4388;
extern float DAT_14372c510;
extern float DAT_142c48d60;

Source* FUN_14006b1f0();

float FUN_140bc4c00()
{
    Object* object = DAT_145aa4388;
    float divisor = DAT_14372c510;
    Source* source = FUN_14006b1f0();
    float value = object->unknown058.unknown008(source->unknown1d0);
    float maxValue = DAT_142c48d60;
    float quotient = value / divisor;
    if (quotient > maxValue)
        quotient = maxValue;
    else if (quotient < 0.0f)
        quotient = 0.0f;
    return quotient;
}
}   // namespace f4m_140bc4c00
