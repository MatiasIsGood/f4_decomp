// src/f4staging/f4blk_1417a0000_8_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x1417a84c0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a84c0 {
// hkpDeformableAngSchema::computeMaxImpulse  // src: PC_PDB_2019 0x1417a84c0
// Written after the Havok 2014.1.0 SDK (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl and .h).
// Maximum angular impulse of a deformable constraint about a rotation axis: the yield impulse while the rotation is
// within the initial angle, blending toward the ultimate impulse as the angle grows past the tau toward the maximum
// angle, and the yield impulse alone otherwise.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and .inl (the one member used);
// a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    static __forceinline void _multiply(const typename hkRealTypes<FT>::SymmetricMatrix3& t, typename hkRealTypes<FT>::VectorParameter vIn, typename hkRealTypes<FT>::Vector& vOut)
    {
        typename hkRealTypes<FT>::Vector tmp0;     tmp0.setMul(t.m_diag, vIn);
        typename hkRealTypes<FT>::Vector tmp1;     tmp1.setMul(t.m_offDiag, vIn);
        typename hkRealTypes<FT>::Vector tmp2;
        tmp2.template setPermutation<hkVectorPermutation::YZXW>(vIn);
        tmp1.template setPermutation<hkVectorPermutation::ZXYW>(tmp1);

        tmp0.addMul(t.m_offDiag, tmp2);
        vOut.setAdd(tmp0, tmp1);
    }
};

// src: PDB 1.10.155 (class, member and method names, the layout; the four quaternion members are a gap named by its
// offset); a private stand-in until include/ has the class
class hkpDeformableAngSchema
{
public:
    void computeMaxImpulse(const hkVector4f& vRotationAxis, hkVector4f& vMaxAngImpulseOut) const;

    const hkSimdReal getCosInitialAngle() const { return m_ultimateStrengthDiag.getComponent<3>(); }
    const hkSimdReal getCosMaxAngle() const { return m_ultimateStrengthOffDiag.getComponent<3>(); }
    const hkSimdReal getTau() const { return m_yieldStrengthDiag.getComponent<3>(); }

    hkVector4f m_yieldStrengthDiag;
    hkVector4f m_yieldStrengthOffDiag;
    hkVector4f m_ultimateStrengthDiag;
    hkVector4f m_ultimateStrengthOffDiag;
    unsigned char unknown040[0x40];
};

void hkpDeformableAngSchema::computeMaxImpulse(const hkVector4f& vRotationAxis, hkVector4f& vMaxAngImpulseOut) const
{
    const hkSimdReal sinHalfSq = vRotationAxis.lengthSquared<3>();
    const hkSimdReal invSinHalf = sinHalfSq.sqrtInverse();
    hkVector4f u;
    u.setMul(invSinHalf, vRotationAxis);
    u.setSelect(sinHalfSq.greater(hkSimdReal::getConstant<HK_QUADREAL_EPS_SQRD>()), u, hkVector4f::getConstant<HK_QUADREAL_1000>());

    const hkSimdReal cosA = hkSimdReal::getConstant<HK_QUADREAL_1>() - (sinHalfSq + sinHalfSq);
    const hkSimdReal cosA0 = getCosInitialAngle();
    const hkSimdReal cosAMax = getCosMaxAngle();
    const hkSimdReal sinHalfAMaxSq = (hkSimdReal::getConstant<HK_QUADREAL_1>() - cosAMax) * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();

    hkSymmetricMatrix3f yl;
    yl.m_diag = m_yieldStrengthDiag;
    yl.m_offDiag = m_yieldStrengthOffDiag;
    hkSymmetricMatrix3f ul;
    ul.m_diag = m_ultimateStrengthDiag;
    ul.m_offDiag = m_ultimateStrengthOffDiag;

    hkVector4f yieldImpulse;
    hkSymmetricMatrixUtilImpl<float>::_multiply(yl, u, yieldImpulse);
    yieldImpulse.setAbs(yieldImpulse);
    hkVector4f ultimateImpulse;
    hkSymmetricMatrixUtilImpl<float>::_multiply(ul, u, ultimateImpulse);
    ultimateImpulse.setAbs(ultimateImpulse);

    hkSimdReal angleFactor;
    angleFactor.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(sinHalfSq, sinHalfAMaxSq);
    angleFactor.setMax(angleFactor - getTau(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    angleFactor.zeroIfFalse(cosA.less(cosA0));

    vMaxAngImpulseOut.setInterpolate(yieldImpulse, ultimateImpulse, angleFactor);
}
}   // namespace f4m_1417a84c0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a8680
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a8680 {
// hkpDeformableLinSchema::computeMaxImpulse  // src: PC_PDB_2019 0x1417a8680
// Written after the Havok 2014.1.0 SDK (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl and .h).
// Maximum impulse of a deformable linear constraint along a movement direction: the yield impulse below the yield
// distance, blending toward the ultimate impulse as the distance error grows past the tau, and none while the
// constraint has not been stretched.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and .inl (the one member used);
// a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    static __forceinline void _multiply(const typename hkRealTypes<FT>::SymmetricMatrix3& t, typename hkRealTypes<FT>::VectorParameter vIn, typename hkRealTypes<FT>::Vector& vOut)
    {
        typename hkRealTypes<FT>::Vector tmp0;     tmp0.setMul(t.m_diag, vIn);
        typename hkRealTypes<FT>::Vector tmp1;     tmp1.setMul(t.m_offDiag, vIn);
        typename hkRealTypes<FT>::Vector tmp2;
        tmp2.template setPermutation<hkVectorPermutation::YZXW>(vIn);
        tmp1.template setPermutation<hkVectorPermutation::ZXYW>(tmp1);

        tmp0.addMul(t.m_offDiag, tmp2);
        vOut.setAdd(tmp0, tmp1);
    }
};

// src: PDB 1.10.155 (class, member and method names, the layout); a private stand-in until include/ has the class
class hkpDeformableLinSchema
{
public:
    void computeMaxImpulse(const hkVector4f& vMovementDir, hkVector4f& vMaxLinImpulseOut) const;

    const hkSimdReal getInitialDistance() const { return m_offsetA.getComponent<3>(); }
    const hkSimdReal getMaxDistance() const { return m_offsetB.getComponent<3>(); }
    const hkSimdReal getTau() const { return m_ultimateStrengthDiag.getComponent<3>(); }

    hkVector4f m_yieldStrengthDiag;
    hkVector4f m_yieldStrengthOffDiag;
    hkVector4f m_ultimateStrengthDiag;
    hkVector4f m_ultimateStrengthOffDiag;
    hkVector4f m_pivotA;
    hkVector4f m_pivotB;
    hkVector4f m_offsetA;
    hkVector4f m_offsetB;
};

void hkpDeformableLinSchema::computeMaxImpulse(const hkVector4f& vMovementDir, hkVector4f& vMaxLinImpulseOut) const
{
    const hkSimdReal dSq = vMovementDir.lengthSquared<3>();
    const hkSimdReal invD = dSq.sqrtInverse();
    hkVector4f vDir;
    vDir.setMul(invD, vMovementDir);
    vDir.setSelect(dSq.greater(hkSimdReal::getConstant<HK_QUADREAL_EPS_SQRD>()), vDir, hkVector4f::getConstant<HK_QUADREAL_1000>());

    const hkSimdReal d = dSq * invD;
    const hkSimdReal d0 = getInitialDistance();
    const hkSimdReal dErr = d - d0;

    hkSymmetricMatrix3f y;
    y.m_diag = m_yieldStrengthDiag;
    y.m_offDiag = m_yieldStrengthOffDiag;
    hkSymmetricMatrix3f u;
    u.m_diag = m_ultimateStrengthDiag;
    u.m_offDiag = m_ultimateStrengthOffDiag;

    hkVector4f yieldImpulse;
    hkSymmetricMatrixUtilImpl<float>::_multiply(y, vDir, yieldImpulse);
    yieldImpulse.setAbs(yieldImpulse);
    hkVector4f ultimateImpulse;
    hkSymmetricMatrixUtilImpl<float>::_multiply(u, vDir, ultimateImpulse);
    ultimateImpulse.setAbs(ultimateImpulse);

    hkSimdReal distScale;
    distScale.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(d, getMaxDistance());
    distScale.setMax(distScale - getTau(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    distScale.zeroIfFalse(dErr.greaterZero());

    vMaxLinImpulseOut.setInterpolate(yieldImpulse, ultimateImpulse, distScale);
}
}   // namespace f4m_1417a8680
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a8f50
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a8f50 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: reasoned layout for the packed solver velocities and inverse inertia and mass
class __declspec(align(16)) hknpSolverVelocity
{
public:
    hkFloat32 m_linearVelocity[3];
    hkFloat32 m_angularVelocity[3];
    hkHalf m_invMasses[4];

    const hkVector4f& angularTailAndInverseMasses() const
    {
        return *reinterpret_cast<const hkVector4f*>(&m_angularVelocity[1]);
    }
};

// src: reasoned layout for the packed sums of linear and angular velocity
class __declspec(align(16)) hknpSolverSumVelocity
{
public:
    hkFloat32 m_linearVelocity[3];
    hkFloat32 m_angularVelocity[3];
};

namespace
{
// src: reasoned names for the unpacked velocities and solver sums of each body
class hknpVelocityAccumulator
{
public:
    enum VelocityComponent
    {
        Linear,
        Angular,
        NumComponents
    };

    hkVector4f m_velocity[NumComponents];
    hkVector4f m_inverseInertiaAndMass;
    hkVector4f m_sum[NumComponents];

    __forceinline void load(const hknpSolverVelocity& velocity, const hknpSolverSumVelocity& sum)
    {
        m_velocity[Linear].load<4>(velocity.m_linearVelocity);
        m_velocity[Angular].load<4, HK_IO_NATIVE_ALIGNED>(velocity.m_angularVelocity);
        m_velocity[Angular].zeroComponent<3>();
        hkHalf8Util::unpackSecond(velocity.angularTailAndInverseMasses(), m_inverseInertiaAndMass);

        m_sum[Linear].load<4>(sum.m_linearVelocity);
        m_sum[Angular].load<4, HK_IO_NATIVE_ALIGNED>(sum.m_angularVelocity);
        m_sum[Angular].zeroComponent<3>();
    }

    __forceinline void simpleLastIntegrate(hkVector4fParameter integrateFactor, hkSimdFloat32Parameter lastIntegFactor)
    {
        // Q14: Retain the old sums in local vectors during integration.
        hkVector4f linearSum = m_sum[Linear];
        hkVector4f linearDelta;
        linearDelta.setSub(m_velocity[Linear], linearSum);
        linearSum.addMul(linearDelta, integrateFactor);
        m_sum[Linear] = linearSum;

        hkVector4f angularSum = m_sum[Angular];
        hkVector4f angularDelta;
        angularDelta.setSub(m_velocity[Angular], angularSum);
        angularDelta.mul(integrateFactor);
        angularDelta.add(angularSum);
        // Q14: Read the integrated linear sum before writing the angular sum.
        const hkVector4f integratedLinear = m_sum[Linear];
        angularDelta.store<4>(&m_sum[Angular](0));
        m_sum[Linear].setMul(lastIntegFactor, integratedLinear);
        // Q14: Scale the stored angular components together.
        hkVector4f scaledAngular;
        scaledAngular.load<4>(&lastIntegFactor.m_real.m128_f32[0]);
        hkVector4f storedAngular;
        storedAngular.load<4>(&m_sum[Angular](0));
        scaledAngular.mul(storedAngular);
        scaledAngular.store<4>(&m_sum[Angular](0));
    }
};

// src: PC_PDB_2019 0x1417a8f50
struct ExportAccumulators
{
    // src: reasoned names for the two bodies and the cached accumulators
    const hknpSolverVelocity* m_velocities[2];
    const hknpSolverSumVelocity* m_velocitySums[2];
    hknpVelocityAccumulator m_accumulators[2];
    hkBool m_used;

    void use(const hknpSolverInfo& npInfo, const hkSimdFloat32& lastIntegFactor);
};

// src: PC_PDB_2019 0x1417a8f50
void ExportAccumulators::use(const hknpSolverInfo& npInfo, const hkSimdFloat32& lastIntegFactor)
{
    if (m_used)
    {
        return;
    }

    const hknpSolverVelocity* velocityA = m_velocities[0];
    const hknpSolverSumVelocity* sumA = m_velocitySums[0];
    m_used = true;

    m_accumulators[0].load(*velocityA, *sumA);
    // Q14: Reuse the difference vector between the linear and angular updates.
    hknpVelocityAccumulator& first = m_accumulators[0];
    const int linear = hknpVelocityAccumulator::Linear;
    const int angular = hknpVelocityAccumulator::Angular;
    hkVector4f delta;
    delta.setSub(first.m_velocity[linear], first.m_sum[linear]);
    delta.mul(npInfo.m_integrateVelocityFactor);
    delta.add(first.m_sum[linear]);
    first.m_sum[linear] = delta;

    hkVector4f angularSum = first.m_sum[angular];
    delta.setSub(first.m_velocity[angular], angularSum);
    delta.mul(npInfo.m_integrateVelocityFactor);
    delta.add(angularSum);
    // Q14: Read the integrated linear sum before writing the angular sum.
    const hkVector4f integratedLinear = first.m_sum[linear];
    delta.store<4>(&first.m_sum[angular](0));

    first.m_sum[linear].setMul(lastIntegFactor, integratedLinear);
    // Q14: Scale the stored angular components together.
    hkVector4f scaledAngular;
    scaledAngular.load<4>(&lastIntegFactor.m_real.m128_f32[0]);
    hkVector4f storedAngular;
    storedAngular.load<4>(&first.m_sum[angular](0));
    scaledAngular.mul(storedAngular);
    scaledAngular.store<4>(&first.m_sum[angular](0));

    const hknpSolverVelocity* velocityB = m_velocities[1];
    const hknpSolverSumVelocity* sumB = m_velocitySums[1];
    m_accumulators[1].load(*velocityB, *sumB);
    m_accumulators[1].simpleLastIntegrate(npInfo.m_integrateVelocityFactor, lastIntegFactor);
}
}
}   // namespace f4m_1417a8f50
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
