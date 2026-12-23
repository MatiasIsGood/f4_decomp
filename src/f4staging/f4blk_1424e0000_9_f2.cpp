// src/f4staging/f4blk_1424e0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1424e9a20
namespace f4m_1424e9a20 {
// FUN_1424e9a20: 152 bytes.
// Real name (PC_PDB_2019): MovementUtils::ComputeRotationFromDelta
// Declaration: float MovementUtils::ComputeRotationFromDelta(float afCurrentAngle, float afTargetAngle, float afTimeDelta)
// Decorated: ?ComputeRotationFromDelta@MovementUtils@@YAMMMM@Z
// Original source file: BSPathfinding/MovementUtils.cpp
// Tag it: // src: PC_PDB_2019 0x1424e9a20
// Read it with `python3 f4check.py --disasm 0x1424e9a20` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace MovementUtils {

// src: PC_PDB_2019 0x1424e9a20
// Turn speed needed to go from the current angle to the target angle (wrapped to [-PI, PI]) within afTimeDelta.
float ComputeRotationFromDelta(float afCurrentAngle, float afTargetAngle, float afTimeDelta)
{
    if (afTimeDelta > 0.0f) {
        float fDelta = afTargetAngle - afCurrentAngle;
        if (fDelta > 3.1415927f) {
            fDelta = fmodf(fDelta - -3.1415927f, 6.2831855f) - 3.1415927f;
        } else if (fDelta < -3.1415927f) {
            fDelta = fmodf(fDelta - -3.1415927f, 6.2831855f) + 3.1415927f;
        }
        return fDelta / afTimeDelta;
    }
    return 0.0f;
}

}  // namespace MovementUtils
}   // namespace f4m_1424e9a20

// @f4 0x1424e9fc0
namespace f4m_1424e9fc0 {
// Returns the elevation angle of a direction: atan2 of its z against the length of its x/y part.
float FUN_1424e9fc0(const float* direction)
{
    return atan2f(direction[2], sqrtf(direction[0] * direction[0] + direction[1] * direction[1]));
}
}   // namespace f4m_1424e9fc0

// @f4 0x1424e9ff0
namespace f4m_1424e9ff0 {
extern "C" float FUN_142936e22(float y, float x);
extern "C" float DAT_142c49ddc;
extern "C" float DAT_142c54430;
extern "C" float DAT_142c49dd8;
extern "C" float DAT_142eac494;

struct Vec2_1424e9ff0 {
    float x;
    float y;
};

extern "C" float FUN_1424e9ff0(const Vec2_1424e9ff0* a, const Vec2_1424e9ff0* b)
{
    float angle = FUN_142936e22(b->x, b->y);
    float result = angle - FUN_142936e22(a->x, a->y);
    if (result < DAT_142c49ddc) {
        result += DAT_142c54430;
    }
    if (result > DAT_142c49dd8) {
        result += DAT_142eac494;
    }
    return result;
}
}   // namespace f4m_1424e9ff0
