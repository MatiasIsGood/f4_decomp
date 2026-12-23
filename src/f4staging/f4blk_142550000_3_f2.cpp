// src/f4staging/f4blk_142550000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1425539c0
namespace f4m_1425539c0 {
struct MoveParams_1425539c0 { char pad[0x10]; float speed; };

namespace MovementUtils {
bool ComputeSpeedForDistanceAndTargetSpeed(float, float, float, float, float, float&, float&, bool);
}
extern float DAT_142c4b1b8;

bool FUN_1425539c0(float cur, float dist, float accel, bool flag, MoveParams_1425539c0* p, float target)
{
    if (!(dist > 0.0f) && !(cur >= DAT_142c4b1b8))
        return true;
    float minSpeed = DAT_142c4b1b8;
    if (!flag && cur < minSpeed)
        cur = minSpeed;
    float out = 0.0f;
    float speed = p->speed;
    float rem = dist - speed * accel;
    if (!(rem > 0.0f))
        rem = 0.0f;
    MovementUtils::ComputeSpeedForDistanceAndTargetSpeed(target, target, speed, cur, rem, out, speed, true);
    float now = p->speed;
    if (now > cur) {
        if (now > speed)
            return true;
    }
    if (!(now >= cur)) {
        if (!(now >= speed))
            return true;
    }
    return false;
}
}   // namespace f4m_1425539c0

// @f4 0x142553f60
namespace f4m_142553f60 {
// FUN_142553f60: 255 bytes.
// Real name (PC_PDB_2019): `anonymous namespace'::DampenFacingVelocity
// Declaration: void `anonymous namespace'::DampenFacingVelocity(float aCurrentYawVelocityC, float aYawDistanceRemainingC, float afTimeDelta, float aMaxVelocityCCW, float aMaxVelocityCW, float afMaxAngularAcceleration, float& arDampedYawVelocity)
// Original source file: BSPathfinding/MovementHandlerAgentStandard.cpp
// Tag it: // src: PC_PDB_2019 0x142553f60
// Read it with `python3 f4check.py --disasm 0x142553f60` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace MovementUtils
{
    float LimitAngularVelocityComponent(float afVelocity, float afTimeDelta, float afMaxAngularAcceleration, float afDistance);
}

namespace
{
    // src: PC_PDB_2019 0x142553f60
    void DampenFacingVelocity(float aCurrentYawVelocityC, float aYawDistanceRemainingC, float afTimeDelta, float aMaxVelocityCCW, float aMaxVelocityCW, float afMaxAngularAcceleration, float& arDampedYawVelocity)
    {
        if (afTimeDelta > 0.00001f)
        {
            float fInvTimeDelta = 1.0f / afTimeDelta;
            float fDesired = MovementUtils::LimitAngularVelocityComponent(fInvTimeDelta * aYawDistanceRemainingC, afTimeDelta, afMaxAngularAcceleration, aYawDistanceRemainingC);
            float fAccel = (fDesired - aCurrentYawVelocityC) * fInvTimeDelta;
            float fMinAccel = -afMaxAngularAcceleration;
            float fClamped = fAccel > afMaxAngularAcceleration ? afMaxAngularAcceleration : (fAccel < fMinAccel ? fMinAccel : fAccel);
            float fVelocity = fClamped * afTimeDelta + aCurrentYawVelocityC;
            arDampedYawVelocity = fVelocity > aMaxVelocityCW ? aMaxVelocityCW : (fVelocity < aMaxVelocityCCW ? aMaxVelocityCCW : fVelocity);
        }
        else
        {
            arDampedYawVelocity = aCurrentYawVelocityC;
        }
    }
}
}   // namespace f4m_142553f60
