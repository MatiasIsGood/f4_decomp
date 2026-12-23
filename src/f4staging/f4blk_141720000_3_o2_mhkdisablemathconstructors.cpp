// src/f4staging/f4blk_141720000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141723460
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatHigh")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141723460 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatHigh DAT_142dba630
#undef hkSse_floatThree
#undef hkSse_floatHalf
#undef hkSse_floatHigh

struct hknpMotionCinfo
{
    unsigned short m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;

    void setOrientationAndInertiaLocal(const hkQuaternionf& bodyOrientation, const hkMatrix3f& inertia);
};

// src: PC_PDB_2019 0x141723460
void hknpMotionCinfo::setOrientationAndInertiaLocal(const hkQuaternionf& bodyOrientation,
                                                  const hkMatrix3f& inertia)
{
    hkRotationf eigenVec;
    hkVector4f eigenVal;
    inertia.diagonalizeSymmetricApproximation(eigenVec, eigenVal, 10);
    hkVector4f inverseInertia;
    inverseInertia.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_HIGH>(eigenVal);
    inverseInertia.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    m_inverseInertiaLocal = inverseInertia;
    hkQuaternionf bodyQmotion;
    bodyQmotion.set(eigenVec);
    bodyQmotion.normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    m_orientation.setMul(bodyOrientation, bodyQmotion);
}


}   // namespace f4m_141723460
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatHigh")
#pragma pop_macro("hkSse_floatThree")
