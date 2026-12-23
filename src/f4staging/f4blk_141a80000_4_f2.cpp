// src/f4staging/f4blk_141a80000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a845e0
namespace f4m_141a845e0 {
namespace hkVector2Util
{
    // src: PC_PDB_2019 0x141a845e0
    hkBool edgesIntersect(const hkVector2f& a, const hkVector2f& b,
                          const hkVector2f& c, const hkVector2f& d)
    {
        float denominator = (b.x - a.x) * (d.y - c.y) - (d.x - c.x) * (b.y - a.y);

        float t = (a.y - c.y) * (d.x - c.x) - (a.x - c.x) * (d.y - c.y);
        float u = (a.y - c.y) * (b.x - a.x) - (a.x - c.x) * (b.y - a.y);
        if (denominator < 0.0f)
        {
            denominator = -denominator;
            t = -t;
            u = -u;
        }
        return t > 0.0f && u > 0.0f && t < denominator && u < denominator;
    }
}
}   // namespace f4m_141a845e0
