// src/f4staging/f4blk_140f30000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <math.h>

// @f4 0x140f3c3a0
namespace f4m_140f3c3a0 {
// MovementPlannerAgentDirectControl::CanIgnoreFaceTarget
// src: PDB 1.10.155


extern float DAT_1438a5db0;
extern float DAT_143799b30;
extern float DAT_142c49dd8;
extern float DAT_142c49ddc;
extern float DAT_142c54430;

struct IMovementState {
    bool CanStrafe() const;
    bool CanMoveBackwards() const;
};

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();

    uint8_t unk00[8];
};

struct BSPathingFaceTarget {
    bool HasFaceTarget() const;
    void ComputeTargetAngle(const IMovementState& movementState, NiPoint3& angle) const;
};

template <class T>
struct BSReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct MovementPlannerAgentDirectControl {
    bool CanIgnoreFaceTarget() const;

    const IMovementState* movementState() const
    {
        return *reinterpret_cast<const IMovementState* const*>(reinterpret_cast<const uint8_t*>(this) - 0x10);
    }

    uint8_t unk000[0x10];            // 0x00
    BSReadWriteLock lock;            // 0x10
    uint8_t unk018[0x10];            // 0x18
    float faceTargetAngle;           // 0x28
    uint8_t unk02C[0x14];            // 0x2C
    BSPathingFaceTarget faceTarget;  // 0x40
};

bool MovementPlannerAgentDirectControl::CanIgnoreFaceTarget() const
{
    BSAutoLock<BSReadWriteLock, BSReadLockPolicy> guard(*const_cast<BSReadWriteLock*>(&this->lock));

    bool ignore = true;
    if (this->faceTarget.HasFaceTarget()) {
        ignore = !this->movementState()->CanStrafe();
        if (ignore && this->movementState()->CanMoveBackwards()) {
            NiPoint3 targetAngle;
            const float maxAngle = DAT_143799b30 * DAT_1438a5db0;
            this->faceTarget.ComputeTargetAngle(*this->movementState(), targetAngle);

            float delta = targetAngle.z - this->faceTargetAngle;
            if (delta > DAT_142c49dd8) {
                delta = fmodf(delta - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
            } else if (delta < DAT_142c49ddc) {
                delta = fmodf(delta - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;
            }
            ignore = maxAngle > fabsf(delta);
        }
    }

    return ignore;
}
}   // namespace f4m_140f3c3a0
