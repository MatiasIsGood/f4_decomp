// src/f4staging/f4blk_141740000_e_f2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14174e900
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14174e900 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkMassProperties {
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    char pad28[0x18];
    hkVector4f m_linearVelocity;
    char pad50[0x20];
    hkVector4f m_previousStepAngularVelocity;

    void getAngularVelocity(hkVector4f& angularVelocity) const;
    void setVelocities(const hkVector4f& linearVelocity, const hkVector4f& angularVelocity,
                       const hkVector4f& centerOfMass);
    void setPreviousStepVelocities(const hkVector4f& linearVelocity, const hkVector4f& angularVelocity,
                                   const hkVector4f& centerOfMass);
    void setFromMassProperties(const hkMassProperties& mp, const hkTransformf& massPropertiesTransform);
};

// src: PC_PDB_2019 0x14174e900
void hknpMotion::setFromMassProperties(const hkMassProperties& mp, const hkTransformf& massPropertiesTransform)
{
    hkVector4f linVel = m_linearVelocity;
    hkVector4f angVel;
    getAngularVelocity(angVel);

    hkVector4f prevLinVel = m_linearVelocity;
    hkVector4f prevAngVel;
    prevAngVel._setRotatedDir(m_orientation, m_previousStepAngularVelocity);

    hkVector4f centerOfMass;
    centerOfMass._setTransformedPos(massPropertiesTransform, mp.m_centerOfMass);
    m_centerOfMassAndMassFactor.setXYZ(centerOfMass);

    if (mp.m_mass > 0.0f) {
        hkRotationf bodyRmotion;
        hkRotationf worldRmotion;
        hkVector4f inertiaDiagonal;
        mp.m_inertiaTensor.diagonalizeSymmetricApproximation(bodyRmotion, inertiaDiagonal, 10);
        inertiaDiagonal(3) = mp.m_mass;
        inertiaDiagonal.setMax(inertiaDiagonal, hkVector4f::getConstant<HK_QUADREAL_EPS>());

        worldRmotion.setMul(massPropertiesTransform.getRotation(), bodyRmotion);
        hkQuaternionf worldQmotion;
        worldQmotion.set(worldRmotion);
        hkVector4f inverseLength;
        inverseLength.setAll(worldQmotion.m_vec.lengthInverse<4, HK_ACC_MID, HK_SQRT_IGNORE>());
        worldQmotion.m_vec.mul(inverseLength);

        const hkQuadFloat32 diagonal = inertiaDiagonal.getQuad();
        const hkQuadFloat32 estimate = _mm_rcp_ps(diagonal);
        m_orientation = worldQmotion;

        const hkQuadFloat32 two = _mm_load_ps(
            reinterpret_cast<const float*>(hkMath::hkSse_floatTwo));
        const hkQuadFloat32 correction = _mm_sub_ps(two, _mm_mul_ps(diagonal, estimate));
        hkVector4f inverse(_mm_mul_ps(correction, estimate));
        inverse.store<4, HK_IO_NATIVE_ALIGNED, HK_ROUND_NEAREST>(m_inverseInertia);
    } else {
        for (int i = 0; i < 4; ++i) {
            m_inverseInertia[i].setZero();
        }
    }

    setVelocities(linVel, angVel, m_centerOfMassAndMassFactor);
    setPreviousStepVelocities(prevLinVel, prevAngVel, m_centerOfMassAndMassFactor);
}
}   // namespace f4m_14174e900
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
