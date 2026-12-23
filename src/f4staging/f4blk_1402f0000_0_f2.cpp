// src/f4staging/f4blk_1402f0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1402f08e0
namespace f4m_1402f08e0 {
struct FloatHolder
{
    int unk00;
    int unk04;
    float component;
};

bool FUN_1402f08e0(FloatHolder* a, FloatHolder* b)
{
    return b->component == a->component;
}
}   // namespace f4m_1402f08e0

// @f4 0x1402f0900
namespace f4m_1402f0900 {
struct FloatHolder
{
    int unk00;
    int unk04;
    float component;
};

bool FUN_1402f0900(FloatHolder* a, FloatHolder* b)
{
    return b->component != a->component;
}
}   // namespace f4m_1402f0900

// @f4 0x1402f0960
namespace f4m_1402f0960 {
// src: reasoned — tests the point's third coordinate against an inclusive
// interval.
bool IsPointHeightInRange(const float *point, const void *bounds) {
  const uint8_t *data = static_cast<const uint8_t *>(bounds);
  return point[2] >= *reinterpret_cast<const float *>(data + 8) &&
         point[2] <= *reinterpret_cast<const float *>(data + 0x28);
}
}   // namespace f4m_1402f0960
