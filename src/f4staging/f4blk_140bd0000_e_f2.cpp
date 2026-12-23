// src/f4staging/f4blk_140bd0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bded20
namespace f4m_140bded20 {
namespace VATSMenuPrivate {
struct TargetHeading
{
    uint32_t unk00;
    float heading;      // 0x04
};
}

// Sort comparison of the V.A.T.S. targets: smallest heading first.
int FUN_140bded20(const VATSMenuPrivate::TargetHeading& left, const VATSMenuPrivate::TargetHeading& right)
{
    int order = 0;
    if (left.heading < right.heading)
        order = -1;
    else if (left.heading > right.heading)
        order = 1;
    return order;
}
}   // namespace f4m_140bded20
