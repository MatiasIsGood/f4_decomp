// src/f4staging/f4blk_142490000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142494d50
namespace f4m_142494d50 {
// a navmesh edge near a location, sorted by BSPathing's search for the closest edges
struct ClosestEdge
{
    uint64_t unk00, unk08, unk10, unk18, unk20;
    float distance;           // +0x28
    float heightDifference;   // +0x2C

    bool IsWithinStepHeight() const { return heightDifference > -64.0f && heightDifference < 180.0f; }
};

// edges within the usable height range come first, then the closer edge
int FUN_142494d50(const void* left, const void* right)
{
    const ClosestEdge* a = static_cast<const ClosestEdge*>(left);
    const ClosestEdge* b = static_cast<const ClosestEdge*>(right);
    bool aInRange = a->IsWithinStepHeight();
    bool bInRange = b->IsWithinStepHeight();
    if (aInRange && !bInRange)
        return -1;
    if (!aInRange && bInRange)
        return 1;
    if (a->distance < b->distance)
        return -1;
    return a->distance > b->distance ? 1 : 0;
}
}   // namespace f4m_142494d50
