// src/f4staging/f4blk_141f70000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <intrin.h>

// @f4 0x141f740e0
namespace f4m_141f740e0 {
struct hkbContext;

struct BSSpringState {
    uint8_t data[0x18];
};

float FUN_141f73a50(BSSpringState* spring, float timestep, float maxZRotation, float maxTurnDelta);

struct BSReverseSpineTwistModifier {
    void** vtable;
    uint8_t pad_08[0xac];
    float m_RunSpeed;
    float m_WalkSpeed;
    float m_MaxZRotationRun;
    float m_MaxZRotationWalk;
    float m_MaxTurnDeltaRun;
    float m_MaxTurnDeltaWalk;
    float m_IN_Speed;
    BSSpringState m_SpringZ;
};

static inline float Clamp(float val, float minVal, float maxVal)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&val), _mm_load_ss(&minVal)), _mm_load_ss(&maxVal)));
}

void FUN_141f740e0(BSReverseSpineTwistModifier* self, const hkbContext& __formal, float timestep)
{
    float runSpeed = self->m_RunSpeed;
    float walkSpeed = self->m_WalkSpeed;
    float speedRange = runSpeed - walkSpeed;
    if (speedRange > 0.0f) {
        float clampedSpeed = Clamp(self->m_IN_Speed, walkSpeed, runSpeed);
        float t = (clampedSpeed - walkSpeed) / speedRange;
        float maxTurnDelta = self->m_MaxTurnDeltaWalk - fabsf(self->m_MaxTurnDeltaRun - self->m_MaxTurnDeltaWalk) * t;
        float maxZRotation = self->m_MaxZRotationWalk - fabsf(self->m_MaxZRotationRun - self->m_MaxZRotationWalk) * t;
        FUN_141f73a50(&self->m_SpringZ, timestep, maxZRotation, maxTurnDelta);
    }
}
}   // namespace f4m_141f740e0
