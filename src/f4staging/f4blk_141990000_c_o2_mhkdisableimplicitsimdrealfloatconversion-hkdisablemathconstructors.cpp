// src/f4staging/f4blk_141990000_c_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x14199caf0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace f4m_14199caf0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

// Motion limits of one body (hknpMotionProperties, 0x40 bytes).
struct hknpMotionProperties
{
    unsigned int m_isExclusive;       // 0x00
    unsigned int m_flags;             // 0x04
    float m_gravityFactor;            // 0x08
    float m_timeFactor;               // 0x0c
    float m_maxLinearSpeed;           // 0x10
    float m_maxAngularSpeed;          // 0x14
    float m_linearDamping;            // 0x18
    float m_angularDamping;           // 0x1c
    float m_solverStabilizationSpeedThreshold;   // 0x20
    float m_solverStabilizationSpeedReduction;   // 0x24
    float m_maxDistSqrd;              // 0x28
    float m_maxRotSqrd;               // 0x2c
    float m_invBlockSize;             // 0x30
    short m_pathingUpperThreshold;    // 0x34
    short m_pathingLowerThreshold;    // 0x36
    unsigned char m_numDeactivationFrequencyPasses;        // 0x38
    unsigned char m_deactivationVelocityScaleSquare;       // 0x39
    unsigned char m_minimumPathingVelocityScaleSquare;     // 0x3a
    unsigned char m_spikingVelocityScaleThresholdSquared;  // 0x3b
    unsigned char m_minimumSpikingVelocityScaleSquared;    // 0x3c
    unsigned char padding[3];
};

class hknpSolverIntegrator
{
public:
    template <int N>
    static void _fixupNansAndClipVelocities(const hknpSolverInfo& solverInfo, const hknpMotionProperties* const* motionProperties, hkMxVector<N>& linVel, hkMxVector<N>& angVel);
};

// src: PC_PDB_2019 0x14199caf0
template <int N>
void hknpSolverIntegrator::_fixupNansAndClipVelocities(const hknpSolverInfo& solverInfo, const hknpMotionProperties* const* motionProperties, hkMxVector<N>& linVel, hkMxVector<N>& angVel)
{
    (void)solverInfo;

    hkMxRealf<4> maxLinSpeed;
    hkMxRealf<4> maxAngSpeed;
    hkMxRealf<4> angFactor;
    hkMxRealf<4> linFactor;
    hkMxRealf<4> angSpeedSqrd;
    hkMxRealf<4> linSpeedSqrd;

    // Replace any NaN component of either velocity with zero.
    hkMxVectorf<4> zero;
    hkMxMaskf<4> angIsNaN;
    hkMxMaskf<4> linIsNaN;
    angVel.notEqual(angVel, angIsNaN);
    linVel.notEqual(linVel, linIsNaN);
    zero.setZero();
    linVel.setSelect(linIsNaN, zero, linVel);
    angVel.setSelect(angIsNaN, zero, angVel);

    // Gather each body's linear and angular speed limits.
    maxLinSpeed.gatherWithOffset<16>((const void**)motionProperties);
    maxAngSpeed.gatherWithOffset<20>((const void**)motionProperties);

    // Inverse speed of each velocity, zero when the velocity is at rest.
    linVel.lengthSquared<3>(linSpeedSqrd);
    linFactor.setSqrtInverse<HK_ACC_MID, HK_SQRT_SET_ZERO>(linSpeedSqrd);
    angVel.lengthSquared<3>(angSpeedSqrd);
    angFactor.setSqrtInverse<HK_ACC_MID, HK_SQRT_SET_ZERO>(angSpeedSqrd);

    // Scale each velocity down so its speed does not exceed its limit.
    linFactor.mul(maxLinSpeed);
    angFactor.mul(maxAngSpeed);
    hkMxRealf<4> one;
    one.setConstant<HK_QUADREAL_1>();
    linFactor.setMin(linFactor, one);
    angFactor.setMin(angFactor, one);
    linVel.mul(linFactor);
    angVel.mul(angFactor);
}

template void hknpSolverIntegrator::_fixupNansAndClipVelocities<4>(const hknpSolverInfo&, const hknpMotionProperties* const*, hkMxVector<4>&, hkMxVector<4>&);
}   // namespace f4m_14199caf0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
