// src/f4staging/f4blk_1424e0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>
#include <float.h>

// @f4 0x1424ea060
namespace f4m_1424ea060 {
extern const float DAT_142c49ddc;
extern const float DAT_142c54430;
extern const float DAT_142c49dd8;
extern const float DAT_142eac494;

namespace MovementUtils
{
float ComputePitchOffsetBetweenVectors(const NiPoint3& aVectorFrom, const NiPoint3& aVectorTo);

// src: PC_PDB_2019 0x1424ea060
float ComputePitchOffsetBetweenVectors(const NiPoint3& aVectorFrom, const NiPoint3& aVectorTo)
{
    float toPitch = atan2f(aVectorTo.z, sqrtf(aVectorTo.x * aVectorTo.x + aVectorTo.y * aVectorTo.y));
    float fromPitch = atan2f(aVectorFrom.z, sqrtf(aVectorFrom.x * aVectorFrom.x + aVectorFrom.y * aVectorFrom.y));
    float diff = toPitch - fromPitch;
    if (diff < DAT_142c49ddc)
        diff += DAT_142c54430;
    if (diff > DAT_142c49dd8)
        diff += DAT_142eac494;
    return diff;
}
}
}   // namespace f4m_1424ea060

// @f4 0x1424ea110
namespace f4m_1424ea110 {
namespace MovementUtils
{
    float FUN_1424ea110(const NiPoint3& aVector1, const NiPoint3& aVector2)
    {
        float fDot = aVector1.x * aVector2.x + aVector1.y * aVector2.y + aVector1.z * aVector2.z;
        if (fDot > -1.0f)
        {
            if (fDot < 1.0f)
                return acosf(fDot);
            return 0.0f;
        }
        return 3.14159265f;
    }
}
}   // namespace f4m_1424ea110

// @f4 0x1424ea180
namespace f4m_1424ea180 {
namespace Movement {
// src: PC_PDB_2019 0x1424ea180
struct MaxSpeeds {
    float Speeds[7][4];
};
}

extern const __m128 DAT_142c48f30;
extern const float DAT_142c49180;
extern const float DAT_142c48d60;

// src: reasoned name for the absolute directional component
static inline float DirectionMagnitude(float component)
{
    return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(component), DAT_142c48f30));
}

namespace MovementUtils {
// src: PC_PDB_2019 0x1424ea180
float ComputeCurrentSpeedForNormalizedDirection(
    const NiPoint3& arSpeedVector, const Movement::MaxSpeeds& arCurrentMaxSpeeds,
    float& arRetMinSpeed, float& arRetMaxSpeed)
{
    const float lengthSquared = arSpeedVector.x * arSpeedVector.x +
                                arSpeedVector.y * arSpeedVector.y +
                                arSpeedVector.z * arSpeedVector.z;
    float length = sqrtf(lengthSquared);
    float result = 0.0f;
    if (length > 0.0f) {
        float inverseLength = DAT_142c48d60 / length;
        float x = arSpeedVector.x * inverseLength;
        float y = arSpeedVector.y * inverseLength;
        float walkWeight, runWeight;
        if (length >= DAT_142c49180) {
            walkWeight = 0.0f;
            runWeight = DAT_142c48d60;
        } else if (!(length > DAT_142c48d60)) {
            walkWeight = length;
            runWeight = 0.0f;
        } else {
            runWeight = length - DAT_142c48d60;
            walkWeight = DAT_142c48d60 - runWeight;
        }
        int xDirection = (x >= 0.0f) ? 1 : 0;
        int yDirectionOffset = (y >= 0.0f) ? 0 : 1;
        float xWeight = DirectionMagnitude(x);
        float yWeight = DirectionMagnitude(y);
        int yDirection = 2 + yDirectionOffset;
        float inverseWeight = DAT_142c48d60 / (yWeight + xWeight);
        result = ((arCurrentMaxSpeeds.Speeds[xDirection][1] * walkWeight +
                   runWeight * arCurrentMaxSpeeds.Speeds[xDirection][2]) * xWeight +
                  (arCurrentMaxSpeeds.Speeds[yDirection][1] * walkWeight +
                   runWeight * arCurrentMaxSpeeds.Speeds[yDirection][2]) * yWeight) * inverseWeight;
        arRetMinSpeed = (arCurrentMaxSpeeds.Speeds[xDirection][1] * xWeight +
                         arCurrentMaxSpeeds.Speeds[yDirection][1] * yWeight) * inverseWeight;
        arRetMaxSpeed = (yWeight * arCurrentMaxSpeeds.Speeds[yDirection][2] +
                         xWeight * arCurrentMaxSpeeds.Speeds[xDirection][2]) * inverseWeight;
    } else {
        arRetMinSpeed = arCurrentMaxSpeeds.Speeds[2][1];
        arRetMaxSpeed = arCurrentMaxSpeeds.Speeds[2][2];
    }
    return result;
}
}
}   // namespace f4m_1424ea180

// @f4 0x1424ea320
namespace f4m_1424ea320 {
class NiPoint3 {
public:
    float SqrLength() const { return x * x + y * y + z * z; }
    float Length() const { return sqrtf(SqrLength()); }

    float Unitize() {
        float fLength = Length();
        if (fLength > 1e-06f) {
            float fRecip = 1.0f / fLength;
            x *= fRecip;
            y *= fRecip;
            z *= fRecip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            fLength = 0.0f;
        }
        return fLength;
    }

    float x;
    float y;
    float z;
};

namespace Movement {
struct MaxSpeeds {
    float Speeds[7][4];
};
}  // namespace Movement

namespace MovementUtils {
float ComputeCurrentSpeedForDirection(const NiPoint3& arUnitVector, float afSpeed,
                                      const Movement::MaxSpeeds& arCurrentMaxSpeeds);

// src: PC_PDB_2019 0x1424ea320
float ComputeCurrentSpeedForDirection(const NiPoint3& arSpeedVector, const Movement::MaxSpeeds& arCurrentMaxSpeeds) {
    NiPoint3 unitVector = arSpeedVector;
    const float fSpeed = unitVector.Unitize();
    return ComputeCurrentSpeedForDirection(unitVector, fSpeed, arCurrentMaxSpeeds);
}
}  // namespace MovementUtils
}   // namespace f4m_1424ea320

// @f4 0x1424ea3d0
namespace f4m_1424ea3d0 {
namespace Movement {
struct MaxSpeeds {
  float speeds[7][4];
};
}

namespace MovementUtils {
// src: PC_PDB_2019 0x1424ea3d0
float ComputeCurrentSpeedForDirection(const NiPoint3 &arDirectionVector, float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeeds) {
  float fAbsX = fabsf(arDirectionVector.x);
  float fAbsY = fabsf(arDirectionVector.y);
  if (fAbsX + fAbsY > 0.0f) {
    float fWalk = arCurrentMaxSpeeds.speeds[2][1];
    float fRun = arCurrentMaxSpeeds.speeds[2][2];
    float fNorm;
    if (afSpeedC <= fWalk) {
      if (fWalk > 0.0f)
        fNorm = afSpeedC / fWalk;
      else
        fNorm = 0.0f;
    } else if (afSpeedC >= fRun) {
      if (fRun > 0.0f)
        fNorm = afSpeedC / fRun + 1.0f;
      else
        fNorm = 0.0f;
    } else {
      float fRange = fRun - fWalk;
      if (fRange > 0.0f)
        fNorm = (afSpeedC - fWalk) / fRange + 1.0f;
      else
        fNorm = fWalk;
    }
    int iX = arDirectionVector.x >= 0.0f ? 1 : 0;
    int iY = arDirectionVector.y < 0.0f ? 3 : 2;
    float fSpeedX;
    if (fNorm <= 1.0f)
      fSpeedX = fNorm * arCurrentMaxSpeeds.speeds[iX][1];
    else if (fNorm <= 2.0f)
      fSpeedX = (2.0f - fNorm) * arCurrentMaxSpeeds.speeds[iX][1] + (fNorm - 1.0f) * arCurrentMaxSpeeds.speeds[iX][2];
    else
      fSpeedX = (fNorm - 1.0f) * arCurrentMaxSpeeds.speeds[iX][2];
    fSpeedX *= fAbsX;
    float fSpeedY;
    if (fNorm <= 1.0f)
      fSpeedY = fNorm * arCurrentMaxSpeeds.speeds[iY][1];
    else if (fNorm <= 2.0f)
      fSpeedY = (2.0f - fNorm) * arCurrentMaxSpeeds.speeds[iY][1] + (fNorm - 1.0f) * arCurrentMaxSpeeds.speeds[iY][2];
    else
      fSpeedY = (fNorm - 1.0f) * arCurrentMaxSpeeds.speeds[iY][2];
    fSpeedY *= fAbsY;
    return sqrtf(fSpeedX * fSpeedX + fSpeedY * fSpeedY);
  }
  return 0.0f;
}
}
}   // namespace f4m_1424ea3d0

// @f4 0x1424ea5d0
namespace f4m_1424ea5d0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 operator-(const NiPoint3 &v) const { return NiPoint3(x - v.x, y - v.y, z - v.z); }
    NiPoint3 operator+(const NiPoint3 &v) const { return NiPoint3(x + v.x, y + v.y, z + v.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3 Cross(const NiPoint3 &v) const {
        return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }
    float Dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
    float SqrLength() const { return Dot(*this); }
};
struct MovementBand {
    float idle, walk, run, sprint;
};
struct MovementRates {
    MovementBand directions[6];
    MovementBand turning;
};
extern float DAT_14659466c;
extern float DAT_1438a4640;
extern const NiPoint3 DAT_1438487c0;

// src: reasoned from the planar destination test and speed-dependent turning circle.
bool CanReachDestinationByTurning(const NiPoint3 &origin, const NiPoint3 &target, float heading,
                                  float speed, const MovementRates &rates) {
    NiPoint3 forward(sinf(heading), cosf(heading), 0.0f);
    float lateral = (target - origin).Cross(forward).z;
    bool reachable = true;
    if (fabsf(lateral) > 0.1f) {
        const MovementBand &ratesForward = rates.directions[2];
        float gait;
        float walk = ratesForward.walk;
        float run = ratesForward.run;
        if (speed <= walk) {
            gait = walk > 0.0f ? speed / walk : 0.0f;
        } else if (speed >= run) {
            gait = run > 0.0f ? 1.0f + speed / run : 0.0f;
        } else {
            float range = run - walk;
            gait = range > 0.0f ? 1.0f + (speed - walk) / range : walk;
        }

        float turnRate;
        if (gait <= 1.0f)
            turnRate = rates.turning.walk;
        else if (gait <= 2.0f)
            turnRate = (2.0f - gait) * rates.turning.walk + (gait - 1.0f) * rates.turning.run;
        else
            turnRate = rates.turning.run;

        if (turnRate >= DAT_14659466c) {
            const float radiusSquared = (DAT_1438a4640 / turnRate) * speed * 0.318309886f;
            const float radius = sqrtf(radiusSquared);
            float sign = lateral < 0.0f ? -1.0f : 1.0f;
            NiPoint3 offset = forward.Cross(DAT_1438487c0) * radius * sign;
            NiPoint3 center = origin + offset;
            NiPoint3 delta(target.x - center.x, target.y - center.y, 0.0f);
            reachable = delta.SqrLength() >= radiusSquared;
        } else {
            reachable = false;
        }
    }
    return reachable;
}
}   // namespace f4m_1424ea5d0

// @f4 0x1424eaa70
namespace f4m_1424eaa70 {
namespace MovementUtils
{
// src: PC_PDB_2019 0x1424eaa70
bool EstimateTransitionDistance(float afCurrentSpeed, float afTargetSpeed, float afAcceleration,
    float afDeceleration, float& arOutDistance, float& arOutTime)
{
    const float delta = afTargetSpeed - afCurrentSpeed;
    const float rate = delta >= 0.0f ? afAcceleration : afDeceleration;
    bool valid = false;
    if (rate > 0.0f)
    {
        const float time = fabsf(delta) / rate;
        const float distance = (afCurrentSpeed + delta * 0.5f) * time;
        arOutTime = time;
        arOutDistance = distance;
        valid = true;
    }
    else
    {
        arOutTime = FLT_MAX;
        arOutDistance = FLT_MAX;
    }
    return valid;
}
}
}   // namespace f4m_1424eaa70

// @f4 0x1424eaae0
namespace f4m_1424eaae0 {
// Solves a constant-acceleration move for its duration and final speed:
//   distance = initialSpeed * t + acceleration * t^2 / 2
// so t = (sqrt(initialSpeed^2 + 2 * acceleration * distance) - initialSpeed)
//     / acceleration, and the final speed is initialSpeed + acceleration * t.
// The move is only solved when the acceleration is at least 5.0 and the
// radicand is not negative.  src: reasoned name (movement module; the
// neighbouring helpers in this unit are the MovementAgent/MovementArbiter
// solvers)
bool SolveAcceleratedMove(float acceleration, float distance, float initialSpeed,
                          float* outDuration, float* outSpeed)
{
    bool solved = acceleration >= 5.0f;
    if (solved) {
        float radicand = 2.0f * acceleration * distance + initialSpeed * initialSpeed;
        solved = radicand >= 0.0f;
        if (solved) {
            float duration = (sqrtf(radicand) - initialSpeed) / acceleration;
            *outDuration = duration;
            *outSpeed = duration * acceleration + initialSpeed;
        }
    }
    return solved;
}
}   // namespace f4m_1424eaae0

// @f4 0x1424eab50
namespace f4m_1424eab50 {
// src: PC_PDB_2019 0x1424eab50

extern "C" const float DAT_142c4b1b8;

namespace MovementUtils {

bool ComputeSpeedForDistanceAndTargetSpeed(
    float afAcceleration,
    float afDeceleration,
    float afCurrentSpeed,
    float afTargetSpeed,
    float afDistance,
    float& arfOutTime,
    float& arfOutSpeed,
    bool abValidateAcceleration)
{
    float accel = (afCurrentSpeed > afTargetSpeed) ? -afDeceleration : afAcceleration;
    if (abValidateAcceleration && fabsf(accel) < DAT_142c4b1b8) {
        return false;
    }

    float disc = (afTargetSpeed * afTargetSpeed) - (accel * 2.0f * afDistance);
    bool valid = (disc >= 0.0f);
    if (valid) {
        float speed = sqrtf(disc);
        arfOutSpeed = speed;
        arfOutTime = (afTargetSpeed - speed) / accel;
    }
    return valid;
}

} // namespace MovementUtils
}   // namespace f4m_1424eab50

// @f4 0x1424eabd0
namespace f4m_1424eabd0 {
namespace MovementUtils {
float LimitAngularVelocityComponent(float afRequestedAngularVelocityC, float afFrameDeltaTimeC, float afMaxAccelerationC, float afAngularDistanceC);
}

// src: PC_PDB_2019 0x1424eabd0
float MovementUtils::LimitAngularVelocityComponent(float afRequestedAngularVelocityC, float afFrameDeltaTimeC, float afMaxAccelerationC, float afAngularDistanceC)
{
    if (afAngularDistanceC > 3.14159274f)
        afAngularDistanceC = fmodf(afAngularDistanceC - -3.14159274f, 6.28318548f) - 3.14159274f;
    else if (afAngularDistanceC < -3.14159274f)
        afAngularDistanceC = fmodf(afAngularDistanceC - -3.14159274f, 6.28318548f) + 3.14159274f;
    float fAbsVelocity = fabsf(afRequestedAngularVelocityC);
    float fLimit = fAbsVelocity;
    float fAbsDistance = fabsf(afAngularDistanceC);
    float fAcceleration = (fAbsVelocity > 0.0f) ? -afMaxAccelerationC : afMaxAccelerationC;
    float fRadicand = fAcceleration * -2.0f * fAbsDistance;
    if (fRadicand >= 0.0f)
        fLimit = sqrtf(fRadicand);
    float fReduction = afFrameDeltaTimeC * 0.5f * afMaxAccelerationC;
    if (fLimit <= fReduction)
        fReduction = 0.0f;
    fLimit -= fReduction;
    float fResult = fAbsVelocity > fLimit ? fLimit : fAbsVelocity;
    if (afRequestedAngularVelocityC < 0.0f)
        fResult = -fResult;
    return fResult;
}
}   // namespace f4m_1424eabd0
