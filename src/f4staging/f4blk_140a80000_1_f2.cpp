// src/f4staging/f4blk_140a80000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140a81740
namespace f4m_140a81740 {
// src: reasoned name. The object the getter returns: its part at +0xd8.
struct LevelSource {
    char unk00[0xd8];
    void* part;  // D8
};

LevelSource* FUN_14006b1f0();      // returns the source object
float FUN_140a0da30(void* part);   // reads the level from the part

// src: reasoned name. Whether the source's level is below full.
bool FUN_140a81740()
{
    return FUN_140a0da30(FUN_14006b1f0()->part) < 100.0f;
}
}   // namespace f4m_140a81740
