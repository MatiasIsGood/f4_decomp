// src/f4staging/f4blk_142530000_9_o2_mnipoint3a-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSIntrusiveRefCounted.h"
#include "IMovementState.h"

// @f4 0x142539980
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_142539980 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

static inline __m128 loadRow(const NiPoint4 &row) { return _mm_load_ps(row.m_pt); }

// Q14: The last column weights Y before X. All three sums use the same grouping.
template <int first, int second> static inline __m128 rotate(const __m128 *axes, __m128 row) {
    NiMatrix3 scaled;
    _mm_store_ps(scaled.m_pEntry[first].m_pt,
                 _mm_mul_ps(_mm_shuffle_ps(row, row, first * 0x55), axes[first]));
    _mm_store_ps(scaled.m_pEntry[second].m_pt,
                 _mm_mul_ps(_mm_shuffle_ps(row, row, second * 0x55), axes[second]));
    _mm_store_ps(scaled.m_pEntry[2].m_pt, _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), axes[2]));
    return _mm_add_ps(_mm_add_ps(loadRow(scaled.m_pEntry[0]), loadRow(scaled.m_pEntry[1])),
                      loadRow(scaled.m_pEntry[2]));
}
static inline NiMatrix3 multiply(const NiMatrix3 &a, const NiMatrix3 &b) {
    const __m128 axes[] = {loadRow(a.m_pEntry[0]), loadRow(a.m_pEntry[1]), loadRow(a.m_pEntry[2])};
    NiMatrix3 result;
    NiPoint4 first = b.m_pEntry[0];
    NiPoint4 second = b.m_pEntry[1];
    _mm_store_ps(result.m_pEntry[0].m_pt, rotate<0, 1>(axes, loadRow(first)));
    NiPoint4 third = b.m_pEntry[2];
    _mm_store_ps(result.m_pEntry[1].m_pt, rotate<0, 1>(axes, loadRow(second)));
    _mm_store_ps(result.m_pEntry[2].m_pt, rotate<1, 0>(axes, loadRow(third)));
    return result;
}

static inline NiPoint3A project(const NiMatrix3 &m, const NiPoint3 &v) {
    NiPoint3A result;
    result.x = m.m_pEntry[0].v.x * v.x + m.m_pEntry[1].v.x * v.y + m.m_pEntry[2].v.x * v.z;
    result.y = m.m_pEntry[0].v.y * v.x + m.m_pEntry[1].v.y * v.y + m.m_pEntry[2].v.y * v.z;
    result.z = m.m_pEntry[0].v.z * v.x + m.m_pEntry[1].v.z * v.y + m.m_pEntry[2].v.z * v.z;
    return result;
}

namespace MovementUtils {
void ComputeRotationFromEulerAngles(float afZAngle, float afXAngle, float afYAngle,
                                    NiMatrix3 &arOutRotation);
}
extern const NiPoint3 DAT_1438a9020;

class MovementArbiter : public BSIntrusiveRefCounted {
  public:
    virtual ~MovementArbiter();
    const IMovementState *pMovementState;
};
class IMovementQueryDeltas {
  public:
    virtual void GetPredictedLocation(NiPoint3 &) const = 0;
};
class IMovementDeltaStore {
  public:
    virtual ~IMovementDeltaStore();
};
struct MovementData {
    __declspec(align(16)) NiPoint3A MovementRotation, RotationSpeed;
    float fMovementSpeed;
};
struct MovementHandlerOutputDataSmallDelta : MovementData {
    float fTimeDelta;
};
class MovementPostUpdateArbiter : public MovementArbiter,
                                  public IMovementQueryDeltas,
                                  public IMovementDeltaStore {
  public:
    struct StateData {
        MovementHandlerOutputDataSmallDelta LastOutputData;
        NiPoint3 LastLocation, LastOrientation;
        float fLastFrameDelta;
    } State;
    NiPoint3 LastDeltaRequested;
    bool bLastDeltaRequestedStored;
    class IMovementControllerRegisterInterface *pRegisterInterface;
    virtual void GetPredictedLocation(NiPoint3 &arRetLocation) const;
};

// src: PC_PDB_2019 0x142539980
void MovementPostUpdateArbiter::GetPredictedLocation(NiPoint3 &arRetLocation) const {
    arRetLocation = State.LastLocation;
    NiMatrix3 actorCCRot;
    const NiPoint3 &angles = State.LastOrientation;
    MovementUtils::ComputeRotationFromEulerAngles(angles.z, angles.x, angles.y, actorCCRot);
    if (bLastDeltaRequestedStored) {
        NiPoint3 delta = actorCCRot * LastDeltaRequested;
        arRetLocation += delta;
    } else {
        NiMatrix3 moveRot;
        const NiPoint3 &movement = State.LastOutputData.MovementRotation;
        MovementUtils::ComputeRotationFromEulerAngles(movement.z, movement.x, movement.y, moveRot);
        NiMatrix3 combined = multiply(actorCCRot, moveRot);
        __declspec(align(16)) NiPoint3A direction = project(combined, DAT_1438a9020);
        __m128 speed = _mm_set1_ps(State.LastOutputData.fMovementSpeed);
        // Q14: Keep the scaled direction in an aligned point before applying frame time.
        NiPoint4 velocity;
        _mm_store_ps(velocity.m_pt, _mm_mul_ps(direction, speed));
        __m128 frameTime = _mm_set1_ps(State.fLastFrameDelta);
        NiPoint3A delta = _mm_mul_ps(loadRow(velocity), frameTime);
        arRetLocation += delta;
    }
}
}   // namespace f4m_142539980
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
