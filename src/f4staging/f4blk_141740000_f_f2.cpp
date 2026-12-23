// src/f4staging/f4blk_141740000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14174f400
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14174f400 {
// Bind the reciprocal helper's SIMD constant to the original data symbol.
#define hkSse_floatTwo DAT_142db9e90
#undef hkSse_floatTwo

class hknpMotion
{
public:
    void getInverseInertiaWorld(hkMatrix3f& inverseInertia) const;
    void buildEffMassMatrixAt(const hkVector4f& position, hkMatrix3f& effectiveMass) const;

private:
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];
};

// Subtracts the argument from the destination matrix in place.
extern "C" void FUN_14169ce20(hkMatrix3f* destination, const hkMatrix3f& subtrahend);

// src: decorated symbol in the local symbol table
void hknpMotion::buildEffMassMatrixAt(const hkVector4f& position, hkMatrix3f& effectiveMass) const
{
    hkVector4f inverseInertiaAndMass;
    inverseInertiaAndMass.load<4>(m_inverseInertiaAndMass);
    hkFloat32 inverseMass = inverseInertiaAndMass.getComponent<3>().getReal();
    if (inverseMass == 0.0f) {
        inverseMass = 1.0f;
    }

    hkVector4f offset;
    offset.setSub(position, m_centerOfMassWorld);
    hkMatrix3f skew;
    skew.setCrossSkewSymmetric(offset);
    hkMatrix3f inverseInertiaWorld;
    getInverseInertiaWorld(inverseInertiaWorld);

    effectiveMass.setZero();
    effectiveMass(0, 0) = inverseMass;
    effectiveMass(1, 1) = inverseMass;
    effectiveMass(2, 2) = inverseMass;

    hkMatrix3f skewTimesInertia;
    skewTimesInertia._setMul(skew, inverseInertiaWorld);
    hkMatrix3f angularInverseMass;
    angularInverseMass._setMul(skewTimesInertia, skew);
    FUN_14169ce20(&effectiveMass, angularInverseMass);

    effectiveMass._invertSymmetric();
}
}   // namespace f4m_14174f400
#pragma pop_macro("hkSse_floatTwo")
