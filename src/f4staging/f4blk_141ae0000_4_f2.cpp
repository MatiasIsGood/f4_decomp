// src/f4staging/f4blk_141ae0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ae41d0
namespace f4m_141ae41d0 {
struct Segment_141ae41d0 {
    uint16_t low;       // 0x00
    uint16_t high;      // 0x02
    uint8_t pad04[0x0c];
    uint64_t start;     // 0x10
    uint64_t end;       // 0x18
};

struct Interpolator_141ae41d0 {
    Segment_141ae41d0* segment;

    int64_t FUN_141ae41d0(uint64_t time);
};

int64_t Interpolator_141ae41d0::FUN_141ae41d0(uint64_t time)
{
    Segment_141ae41d0* s = segment;
    float start = (float)s->start;
    float end = (float)s->end;
    if (end == start)
        return s->high;
    float low = (float)s->low;
    float t = ((float)time - start) / (end - start);
    return (int64_t)(t * ((float)s->high - low) + low);
}
}   // namespace f4m_141ae41d0
