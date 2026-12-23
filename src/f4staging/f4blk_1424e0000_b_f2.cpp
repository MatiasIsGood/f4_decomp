// src/f4staging/f4blk_1424e0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>
#include <float.h>

// @f4 0x1424eb0e0
namespace f4m_1424eb0e0 {
namespace Movement {
    struct MaxSpeeds {
        enum Direction { kForward = 2, kDirectionCount = 7 };
        enum Gait { kWalk = 1, kRun = 2, kGaitCount = 4 };
        float speed[kDirectionCount][kGaitCount];
    };
}

namespace MovementUtils {
    // src: PC_PDB_2019 0x1424eb0e0
    float NormalizeSpeed(float speed, const Movement::MaxSpeeds& maxSpeeds)
    {
        const float walkSpeed = maxSpeeds.speed[Movement::MaxSpeeds::kForward][Movement::MaxSpeeds::kWalk];
        float runSpeed = maxSpeeds.speed[Movement::MaxSpeeds::kForward][Movement::MaxSpeeds::kRun];
        float normalizedSpeed;
        if (!(speed > walkSpeed)) {
            normalizedSpeed = walkSpeed > 0.0f ? speed / walkSpeed : 0.0f;
        } else if (!(speed < runSpeed)) {
            normalizedSpeed = runSpeed > 0.0f ? 1.0f + speed / runSpeed : 0.0f;
        } else {
            runSpeed -= walkSpeed;
            normalizedSpeed = runSpeed > 0.0f ? 1.0f + (speed - walkSpeed) / runSpeed : walkSpeed;
        }
        return normalizedSpeed;
    }
}
}   // namespace f4m_1424eb0e0

// @f4 0x1424eb190
namespace f4m_1424eb190 {
// src: PC_PDB_2019 0x1424eb190

namespace Movement {
enum SPEED_DIRECTION { SD_LEFT = 0, SD_RIGHT = 1, SD_FORWARD = 2, SD_BACK = 3, SD_ROTATE = 4 };

// The maximum speeds per direction: a 0 entry, walk, run and sprint.
struct MaxSpeeds {
    float afSpeeds[5][4];
};
}

namespace MovementUtils {
float DenormalizeSpeedForDirection(float afSpeedC, const Movement::SPEED_DIRECTION& areDirectionC,
                                   const Movement::MaxSpeeds& arCurrentMaxSpeedsC, bool abSprintingC);
}

// Converts a normalized speed (0..1 walk, 1..2 run) into a real speed for the direction; forward sprints use the
// sprint speed.
float MovementUtils::DenormalizeSpeedForDirection(float afSpeedC, const Movement::SPEED_DIRECTION& areDirectionC,
                                                  const Movement::MaxSpeeds& arCurrentMaxSpeedsC, bool abSprintingC)
{
    if (areDirectionC == Movement::SD_FORWARD && abSprintingC && afSpeedC >= 1.99f)
        return arCurrentMaxSpeedsC.afSpeeds[Movement::SD_FORWARD][3];
    if (afSpeedC <= 1.0f)
        return afSpeedC * arCurrentMaxSpeedsC.afSpeeds[areDirectionC][1];
    if (afSpeedC <= 2.0f)
        return (2.0f - afSpeedC) * arCurrentMaxSpeedsC.afSpeeds[areDirectionC][1] +
               (afSpeedC - 1.0f) * arCurrentMaxSpeedsC.afSpeeds[areDirectionC][2];
    return (afSpeedC - 1.0f) * arCurrentMaxSpeedsC.afSpeeds[areDirectionC][2];
}
}   // namespace f4m_1424eb190

// @f4 0x1424eb210
namespace f4m_1424eb210 {
class NiPoint3;
namespace Movement
{
    struct MaxSpeeds { float Speeds[7][4]; };
}

namespace MovementUtils
{
    inline float NormalizeSpeed(float speed, const Movement::MaxSpeeds& maxSpeeds)
    {
        const float walk = maxSpeeds.Speeds[2][1];
        const float run = maxSpeeds.Speeds[2][2];
        float result = 0.0f;
        if (speed <= walk)
        {
            result = walk > 0.0f ? speed / walk : 0.0f;
        }
        else if (speed >= run)
        {
            result = run > 0.0f ? speed / run + 1.0f : 0.0f;
        }
        else
        {
            const float range = run - walk;
            result = range > 0.0f ? (speed - walk) / range + 1.0f : walk;
        }
        return result;
    }

    void GetMaxRotationSpeedFromNormalizedSpeed(float, const Movement::MaxSpeeds&, NiPoint3&);

    // src: PC_PDB_2019 0x1424eb210
    void GetMaxRotationSpeedFromSpeed(float afSpeedC, const Movement::MaxSpeeds& arCurrentMaxSpeedsC,
        NiPoint3& arOutMaxRotationSpeed)
    {
        GetMaxRotationSpeedFromNormalizedSpeed(NormalizeSpeed(afSpeedC, arCurrentMaxSpeedsC),
            arCurrentMaxSpeedsC, arOutMaxRotationSpeed);
    }
}
}   // namespace f4m_1424eb210

// @f4 0x1424eb330
namespace f4m_1424eb330 {
namespace Movement
{
    struct MaxSpeeds { float Speeds[7][4]; };
}

namespace MovementUtils
{
    inline float NormalizeSpeed(float speed, const Movement::MaxSpeeds& maxSpeeds)
    {
        const float walk = maxSpeeds.Speeds[2][1];
        const float run = maxSpeeds.Speeds[2][2];
        float result = 0.0f;
        if (speed <= walk)
        {
            result = walk > 0.0f ? speed / walk : 0.0f;
        }
        else if (speed >= run)
        {
            result = run > 0.0f ? speed / run + 1.0f : 0.0f;
        }
        else
        {
            const float range = run - walk;
            result = range > 0.0f ? (speed - walk) / range + 1.0f : walk;
        }
        return result;
    }

    inline void GetMaxRotationSpeedFromNormalizedSpeed(float normalized, const Movement::MaxSpeeds& speeds, NiPoint3& rotation)
    {
        if (normalized <= 1.0f)
        {
            rotation.x = speeds.Speeds[4][1];
            rotation.y = speeds.Speeds[5][1];
            rotation.z = speeds.Speeds[6][1];
        }
        else if (normalized <= 2.0f)
        {
            const float walk = 2.0f - normalized;
            const float run = normalized - 1.0f;
            rotation.x = walk * speeds.Speeds[4][1] + run * speeds.Speeds[4][2];
            rotation.y = walk * speeds.Speeds[5][1] + run * speeds.Speeds[5][2];
            rotation.z = walk * speeds.Speeds[6][1] + run * speeds.Speeds[6][2];
        }
        else
        {
            rotation.x = speeds.Speeds[4][2];
            rotation.y = speeds.Speeds[5][2];
            rotation.z = speeds.Speeds[6][2];
        }
    }

    // src: PC_PDB_2019 0x1424eb330
    float NormalizeAngleAcceleration(float afCurrentSpeedC, float afAccelerationC, const Movement::MaxSpeeds& arCurrentMaxSpeedsC)
    {
        const float speed = NormalizeSpeed(afCurrentSpeedC, arCurrentMaxSpeedsC);
        NiPoint3 rotation;
        GetMaxRotationSpeedFromNormalizedSpeed(speed, arCurrentMaxSpeedsC, rotation);
        return afAccelerationC / rotation.z;
    }
}
}   // namespace f4m_1424eb330

// @f4 0x1424eb3e0
namespace f4m_1424eb3e0 {
namespace Movement
{
    struct MaxSpeeds { float Speeds[7][4]; };
}

namespace MovementUtils
{
    inline float NormalizeSpeed(float speed, const Movement::MaxSpeeds& maxSpeeds)
    {
        const float walk = maxSpeeds.Speeds[2][1];
        const float run = maxSpeeds.Speeds[2][2];
        float result = 0.0f;
        if (speed <= walk)
        {
            result = walk > 0.0f ? speed / walk : 0.0f;
        }
        else if (speed >= run)
        {
            result = run > 0.0f ? speed / run + 1.0f : 0.0f;
        }
        else
        {
            const float range = run - walk;
            result = range > 0.0f ? (speed - walk) / range + 1.0f : walk;
        }
        return result;
    }

    inline void GetMaxRotationSpeedFromNormalizedSpeed(float normalized, const Movement::MaxSpeeds& speeds, NiPoint3& rotation)
    {
        if (normalized <= 1.0f)
        {
            rotation.x = speeds.Speeds[4][1];
            rotation.y = speeds.Speeds[5][1];
            rotation.z = speeds.Speeds[6][1];
        }
        else if (normalized <= 2.0f)
        {
            const float walk = 2.0f - normalized;
            const float run = normalized - 1.0f;
            rotation.x = walk * speeds.Speeds[4][1] + run * speeds.Speeds[4][2];
            rotation.y = walk * speeds.Speeds[5][1] + run * speeds.Speeds[5][2];
            rotation.z = walk * speeds.Speeds[6][1] + run * speeds.Speeds[6][2];
        }
        else
        {
            rotation.x = speeds.Speeds[4][2];
            rotation.y = speeds.Speeds[5][2];
            rotation.z = speeds.Speeds[6][2];
        }
    }

    // src: PC_PDB_2019 0x1424eb3e0
    float DenormalizeAngleAcceleration(float afCurrentSpeedC, float afAccelerationC, const Movement::MaxSpeeds& arCurrentMaxSpeedsC)
    {
        const float speed = NormalizeSpeed(afCurrentSpeedC, arCurrentMaxSpeedsC);
        NiPoint3 rotation;
        GetMaxRotationSpeedFromNormalizedSpeed(speed, arCurrentMaxSpeedsC, rotation);
        return rotation.z * afAccelerationC;
    }
}
}   // namespace f4m_1424eb3e0

// @f4 0x1424eb490
namespace f4m_1424eb490 {
struct NiPoint3 {
  float x, y, z;

  NiPoint3 operator*(float scale) const {
    NiPoint3 v = {x * scale, y * scale, z * scale};
    return v;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    NiPoint3 v = {x - p.x, y - p.y, z - p.z};
    return v;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  float dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
  float length() const { return sqrtf(dot(*this)); }
};

struct MovementAxis {
  union {
    __m128 packed;
    struct {
      float x, y, z, w;
    };
  };
};
struct __declspec(align(16)) BasisRow : NiPoint3 {};
struct MovementBasis {
  BasisRow right, forward, up;
};
void FUN_1424e9d80(float yaw, float pitch, float roll, MovementBasis &basis);
extern const NiPoint3 DAT_145c08da0;

struct Movement {
  MovementAxis angles;
  float speed;

  NiPoint3 velocity() const {
    if (speed > 0) {
      MovementBasis basis;
      FUN_1424e9d80(angles.z, angles.x, angles.y, basis);
      NiPoint3 forward = basis.forward;
      return forward * speed;
    }
    return DAT_145c08da0;
  }
};

void FUN_1424eb490(const Movement &current, const Movement &desired,
                   float acceleration, float deceleration, float dt,
                   Movement &result) {
  NiPoint3 from = current.velocity();
  NiPoint3 to = desired.velocity();
  NiPoint3 change = to - from;
  bool speedingUp =
      (current.speed == 0 || (desired.speed > 0 && from.dot(to) > 0)) &&
      desired.speed > current.speed;
  float limit = (speedingUp ? acceleration : deceleration) * dt;
  float length = change.length();
  if (length > limit) {
    change *= 1.0f / length;
    change *= limit;
    change += from;
    // The limited velocity determines the output angles and speed.
    result.angles.x =
        -atan2f(change.z, sqrtf(change.x * change.x + change.y * change.y));
    result.angles.y = 0;
    result.angles.z = atan2f(change.x, change.y);
    result.speed = change.length();
  } else {
    result.angles.packed = desired.angles.packed;
    result.speed = desired.speed;
  }
}
}   // namespace f4m_1424eb490

// @f4 0x1424ebeb0
namespace f4m_1424ebeb0 {
// src: PC_PDB_2019 0x1424ebeb0
namespace MovementUtils
{
float ComputeSpeedToReachMaxSpeedOnCurveAtDistance(float aCurrentRotationSpeedC, float aRotationAccelerationC, float aMaxRotationSpeedC, float aDistanceC, float aYawDifferenceC)
{
	float time = 0.0f;
	float dist = fabsf(aYawDifferenceC);
	if (aRotationAccelerationC > 0.0f)
	{
		float speed = aCurrentRotationSpeedC;
		if (aCurrentRotationSpeedC * aYawDifferenceC < 0.0f)
		{
			float s = fabsf(aCurrentRotationSpeedC);
			time = fabsf(-s) / aRotationAccelerationC;
			dist += (s + (0.0f - s) * 0.5f) * time;
			speed = 0.0f;
		}
		speed = fabsf(speed);
		float inv = 1.0f / aRotationAccelerationC;
		float dv = aMaxRotationSpeedC - speed;
		float t2 = fabsf(dv) * inv;
		float d2 = (speed + dv * 0.5f) * t2;
		if (d2 > dist)
		{
			time = (sqrtf(aRotationAccelerationC * 2.0f * dist + speed * speed) - speed) * inv;
		}
		else
		{
			time += (dist - d2) / aMaxRotationSpeedC + t2;
		}
	}
	if (time > 0.0f)
	{
		return aDistanceC / time;
	}
	return FLT_MAX;
}
}
}   // namespace f4m_1424ebeb0

// @f4 0x1424ebff0
namespace f4m_1424ebff0 {
float FUN_1424ebff0(float position, float velocity, float targetPosition,
                    float targetVelocity, float dt, float acceleration,
                    float maxSpeed, float positionTolerance, float velocityTolerance)
{
    float distance = targetPosition - position;
    float velocityChange = targetVelocity - velocity;
    float newVelocity = targetVelocity;
    if (fabsf(distance) >= positionTolerance || fabsf(velocityChange) >= velocityTolerance) {
        float travel = distance * acceleration;
        float kinetic = velocityChange * velocityChange * 0.5f;
        float signedAcceleration = acceleration;
        float limit = dt * acceleration;
        if (travel < -kinetic) {
            travel *= -1.0f;
            signedAcceleration = -acceleration;
        }
        float radicand = kinetic + travel;
        if (radicand > velocityTolerance * velocityTolerance * velocityTolerance) {
            float brakeTime = sqrtf(radicand) / acceleration;
            float switchTime = velocityChange / signedAcceleration + brakeTime;
            float change;
            if (dt > switchTime) {
                if (dt > switchTime + brakeTime)
                    change = distance / dt + velocityChange;
                else
                    change = (2.0f * switchTime - switchTime * switchTime / dt - 0.5f * dt) * signedAcceleration;
            } else {
                float targetTravel = (switchTime + brakeTime) * targetVelocity + distance;
                float predictedSpeed = signedAcceleration * dt + velocity;
                float step = predictedSpeed * dt;
                float fraction = 1.0f;
                if (fabsf(step / dt) > velocityTolerance) {
                    float inverseStep = 1.0f / step;
                    float switchFraction = (switchTime * signedAcceleration * switchTime * 0.5f + switchTime * velocity) * inverseStep;
                    if (switchFraction >= 0.0f && switchFraction < fraction)
                        fraction = switchFraction;
                    float targetFraction = inverseStep * targetTravel;
                    if (targetFraction >= 0.0f && targetFraction < fraction)
                        fraction = targetFraction;
                }
                change = (fraction * (velocity + signedAcceleration * dt)) - velocity;
            }
            float lowerLimit = -limit;
            if (change > limit)
                change = limit;
            else if (change < lowerLimit)
                change = lowerLimit;
            newVelocity = change + velocity;
        }
    }
    float minSpeed = -maxSpeed;
    if (newVelocity > maxSpeed)
        newVelocity = maxSpeed;
    else if (newVelocity < minSpeed)
        newVelocity = minSpeed;
    return newVelocity * dt + position;
}
}   // namespace f4m_1424ebff0
