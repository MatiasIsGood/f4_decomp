// src/f4staging/f4blk_140f40000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140f4e4b0
namespace f4m_140f4e4b0 {
struct AvoidPoint {
    float x, y, z;
    unsigned nodeData;
    unsigned group;
};

struct AvoidPointList {
    AvoidPoint* data;
    unsigned capacity;
    unsigned allocationState;
    unsigned size;
};

int FUN_140f4e4b0(const AvoidPointList& points, const AvoidPoint& target, unsigned start, const float& distanceSquared) {
    int found = -1;
    unsigned size = points.size;
    for (unsigned i = start; i < size && found == -1; ++i) {
        const AvoidPoint& point = points.data[i];
        if (point.group == target.group) {
            float dx = target.x - point.x;
            float dy = target.y - point.y;
            float dz = target.z - point.z;
            if (dx * dx + dy * dy + dz * dz < distanceSquared)
                found = i;
        }
    }
    return found;
}
}   // namespace f4m_140f4e4b0
