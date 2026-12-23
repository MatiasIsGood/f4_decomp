// src/f4staging/f4blk_1424f0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424f8a40
namespace f4m_1424f8a40 {
struct Bounds
{
    uint8_t unknown000[8];
    float unknown008;
    uint8_t unknown00c[0x4c];
    float unknown058;
    float unknown05c;
    float unknown060;
    float unknown064;
};

bool FUN_1424f8a40(Bounds* bounds)
{
    float lower = bounds->unknown060;
    float upper = bounds->unknown058;
    if (upper >= lower)
        upper = lower;

    float value = bounds->unknown008;
    if (value >= upper)
    {
        float lowZ = bounds->unknown064;
        float highZ = bounds->unknown05c;
        if (highZ <= lowZ)
            highZ = lowZ;

        if (value < highZ)
            return true;
    }
    return false;
}
}   // namespace f4m_1424f8a40

// @f4 0x1424f8ab0
namespace f4m_1424f8ab0 {
struct NiPoint3
{
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    float LengthSquared() const { return x * x + y * y + z * z; }
};
extern const NiPoint3 DAT_145c08da0;
extern float DAT_146594780;

struct MovementAgent {
    virtual ~MovementAgent();
    unsigned refCount;
    void* movementController;
};
struct IMovementTweenerAgent { virtual ~IMovementTweenerAgent(); };
struct IMovementSetCorrectionData { virtual ~IMovementSetCorrectionData(); };
struct IMovementQueryTweenerState { virtual ~IMovementQueryTweenerState(); };
struct MovementTweenerAgent : MovementAgent, IMovementTweenerAgent, IMovementSetCorrectionData, IMovementQueryTweenerState {
    float elapsed;
};
struct MovementTweenerAgentFixedDelta : MovementTweenerAgent {
    NiPoint3 positionCorrection, position, velocity;
    NiPoint3 rotationCorrection, rotation, angularVelocity;
    float positionStart, positionEnd, rotationStart, rotationEnd, sampleTime;
};

// src: RTTI and the movement correction interface caller
void SetFixedDeltaCorrection(MovementTweenerAgentFixedDelta& agent,
                             const NiPoint3& positionDelta, const NiPoint3& rotationDelta,
                             const NiPoint3& position, const NiPoint3& velocity,
                             const NiPoint3& rotation, const NiPoint3& angularVelocity,
                             float positionStart, float positionEnd, float rotationStart,
                             float rotationEnd, float sampleTime)
{
    float positionDuration = positionEnd - positionStart;
    if (positionDuration > 0.0f) {
        agent.positionStart = positionStart;
        agent.positionEnd = positionEnd;
        agent.sampleTime = sampleTime;
        agent.elapsed = 0.0f;
        float inverse = 1.0f / positionDuration;
        agent.positionCorrection = (positionDelta - velocity * (sampleTime - positionEnd)) * inverse;
        agent.position = position;
        agent.velocity = velocity;
        if (velocity.LengthSquared() < 0.1f * 0.1f)
            agent.velocity = DAT_145c08da0;
    } else {
        agent.positionCorrection = DAT_145c08da0;
        agent.position = DAT_145c08da0;
        agent.velocity = DAT_145c08da0;
        agent.positionStart = agent.positionEnd = 0.0f;
        agent.elapsed = 0.0f;
        agent.sampleTime = 0.0f;
    }
    float rotationDuration = rotationEnd - rotationStart;
    if (rotationDuration > 0.0f) {
        agent.rotationStart = rotationStart;
        agent.rotationEnd = rotationEnd;
        agent.sampleTime = sampleTime;
        float inverse = 1.0f / rotationDuration;
        agent.rotationCorrection = (rotationDelta - angularVelocity * (sampleTime - rotationEnd)) * inverse;
        agent.rotation = rotation;
        agent.angularVelocity = angularVelocity;
        if (agent.angularVelocity.LengthSquared() < DAT_146594780 * DAT_146594780)
            agent.angularVelocity = DAT_145c08da0;
    } else {
        agent.rotationCorrection = DAT_145c08da0;
        agent.rotation = DAT_145c08da0;
        agent.angularVelocity = DAT_145c08da0;
        agent.rotationStart = agent.rotationEnd = 0.0f;
    }
}
}   // namespace f4m_1424f8ab0
