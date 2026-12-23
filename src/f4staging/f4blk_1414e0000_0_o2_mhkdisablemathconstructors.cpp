// src/f4staging/f4blk_1414e0000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414e05c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414e05c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
// src: PC_PDB_2019 hknpMotionCinfo, Mathisto layout drop edec9b8
struct hknpMotionCinfo
{
    hkUint16 m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};
// src: reasoned entry-point name for PC_PDB_2019 0x1414e05c0, hkArray<hknpMotionCinfo>::operator=
// The shared inline assignment supplies the complete runtime operation.
hkArray<hknpMotionCinfo>& CopyMotionConfigurations(hkArray<hknpMotionCinfo>& destination, const hkArray<hknpMotionCinfo>& a)
{
    destination = a;
    return destination;
}

}   // namespace f4m_1414e05c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
