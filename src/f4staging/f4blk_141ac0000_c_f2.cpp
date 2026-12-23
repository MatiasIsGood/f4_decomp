// src/f4staging/f4blk_141ac0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141accf10
namespace f4m_141accf10 {
// A three-component vector.  src: reasoned name
struct Vector3
{
    float m_fX;  // +0x00
    float m_fY;  // +0x04
    float m_fZ;  // +0x08
};

// The object the reference position comes from.  src: reasoned name
struct PositionHolder
{
    char pad0[0x08];
    void* m_pNode;  // +0x08
};

// The global position holder.  src: reasoned name
extern "C" PositionHolder* DAT_145b0d210;

// Returns the 3-float position the distance is measured from.  src: reasoned name
extern "C" Vector3* FUN_141aee410(PositionHolder* aHolder);

// Returns the distance between the point and the holder's position.
// src: reasoned name
float FUN_141accf10(void* self, const Vector3* aPoint)
{
    Vector3* origin = FUN_141aee410(DAT_145b0d210);

    float dx = aPoint->m_fX - origin->m_fX;
    float dy = aPoint->m_fY - origin->m_fY;
    float dz = aPoint->m_fZ - origin->m_fZ;

    float distanceSquared = dx * dx;
    distanceSquared += dy * dy;
    distanceSquared += dz * dz;
    return sqrtf(distanceSquared);
}
}   // namespace f4m_141accf10
