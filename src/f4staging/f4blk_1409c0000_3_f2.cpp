// src/f4staging/f4blk_1409c0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1409c3f60
namespace f4m_1409c3f60 {
// FUN_1409c3f60: reads the fixed movement parameters from a stream: three floats at +0x1c, +0x20 and +0x24, then the
// three floats at +0x10, +0x14 and +0x18, each clamped to 0..1, and last the float at +0x28. Every value comes from the
// stream's float reader (vtable slot 1); its answer is not used. The class name is from RTTI (its vtable holds this
// function in slot 8); its fields and the stream are private stand-ins named by offset.

class Stream
{
public:
    virtual bool unknown000();
    virtual bool unknown008(float& value);
};

class MovementParametersFixed   // src: RTTI
{
public:
    void FUN_1409c3f60(Stream& stream);

    uint8_t unknown000[0x10];
    float unknown010;
    float unknown014;
    float unknown018;
    float unknown01c;
    float unknown020;
    float unknown024;
    float unknown028;
};

void MovementParametersFixed::FUN_1409c3f60(Stream& stream)
{
    stream.unknown008(unknown01c);
    stream.unknown008(unknown020);
    stream.unknown008(unknown024);
    stream.unknown008(unknown010);
    stream.unknown008(unknown014);
    stream.unknown008(unknown018);
    if (unknown010 > 1.0f)
        unknown010 = 1.0f;
    else if (unknown010 < 0.0f)
        unknown010 = 0.0f;
    if (unknown014 > 1.0f)
        unknown014 = 1.0f;
    else if (unknown014 < 0.0f)
        unknown014 = 0.0f;
    if (unknown018 > 1.0f)
        unknown018 = 1.0f;
    else if (unknown018 < 0.0f)
        unknown018 = 0.0f;
    stream.unknown008(unknown028);
}
}   // namespace f4m_1409c3f60
