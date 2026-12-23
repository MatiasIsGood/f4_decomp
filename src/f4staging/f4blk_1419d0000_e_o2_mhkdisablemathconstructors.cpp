// src/f4staging/f4blk_1419d0000_e_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419de0c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419de0c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;                 // 0x00 hkEnum<hkpAccumulatorType, hkUint8>
    hkUint8 m_context;              // 0x01 hkEnum<hkpAccumulatorContext, hkUint8>
    hkUint32 m_deactivationClass;   // 0x04
    hkReal m_gravityFactor;         // 0x08
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const { return reinterpret_cast<const hkRotationf&>(m_scratch0); }
    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    __forceinline const hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        const hkVector4f invA = mA.m_invMasses; const hkVector4f invB = mB.m_invMasses;
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(invA);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(invB);
        hkVector4f linMass; linMass.setAdd(invB, invA);
        linMass.setMax(linMass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        mass1.add(mass0);
        mass1.setW(linMass);
        return mass1.horizontalAdd<4>();
    }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }
    __forceinline void setRHS(hkSimdFloat32Parameter v) { m_linear0.setW(v); }
};

namespace hkJacobianBuilder
{
    // src: PC_PDB_2019 0x1419de0c0
    void buildLinearAndRhsForScrew(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, const hkVector4f& positionA, const hkVector4f& positionB, const hkVector4f& direction, float rhsFactor, float virtMassFactor, float screwPitch, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(positionA, opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(positionB, opaB->getCenterOfMassInWorld());
        hkVector4f cross0; cross0.setCross(massCenterRelative0, direction);
        hkVector4f cross1; cross1.setCross(direction, massCenterRelative1);
        hkSimdFloat32 screwFactor; screwFactor.setFromFloat(screwPitch);
        cross0.addMul(direction, screwFactor);
        cross1.subMul(direction, screwFactor);
        jac->m_angular[0]._setRotatedDir(opaA->getCoreFromWorldMatrix(), cross0);
        jac->m_angular[1]._setRotatedDir(opaB->getCoreFromWorldMatrix(), cross1);
        const hkSimdFloat32 a = jac->getDiag(*opaA, *opaB);
        jac->setUserValue(a);
        jac->setEffMass(hkSimdFloat32::fromFloat(virtMassFactor) / a);

        hkVector4f diff; diff.setSub(positionB, positionA);
        const hkSimdFloat32 rhs = diff.dot<3>(direction) * hkSimdFloat32::fromFloat(rhsFactor);
        jac->setRHS(rhs);
    }
}
}   // namespace f4m_1419de0c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419de280
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419de280 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;                 // 0x00 hkEnum<hkpAccumulatorType, hkUint8>
    hkUint8 m_context;              // 0x01 hkEnum<hkpAccumulatorContext, hkUint8>
    hkUint32 m_deactivationClass;   // 0x04
    hkReal m_gravityFactor;         // 0x08
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const { return reinterpret_cast<const hkRotationf&>(m_scratch0); }
    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    __forceinline const hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        const hkVector4f invA = mA.m_invMasses; const hkVector4f invB = mB.m_invMasses;
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(invA);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(invB);
        hkVector4f linMass; linMass.setAdd(invB, invA);
        linMass.setMax(linMass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        mass1.add(mass0);
        mass1.setW(linMass);
        return mass1.horizontalAdd<4>();
    }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }
};

namespace hkJacobianBuilder
{
    // src: PC_PDB_2019 0x1419de280
    void buildLinearJacobian(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, const hkVector4f& position, const hkVector4f& direction, float invJacFactor, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(position, opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(position, opaB->getCenterOfMassInWorld());
        hkVector4f cross0; cross0.setCross(massCenterRelative0, direction);
        hkVector4f cross1; cross1.setCross(direction, massCenterRelative1);
        jac->m_angular[0]._setRotatedDir(opaA->getCoreFromWorldMatrix(), cross0);
        jac->m_angular[1]._setRotatedDir(opaB->getCoreFromWorldMatrix(), cross1);
        const hkSimdFloat32 a = jac->getDiag(*opaA, *opaB);
        jac->setUserValue(a);
        hkSimdFloat32 invJacFactorSr; invJacFactorSr.setFromFloat(invJacFactor);
        invJacFactorSr.div<HK_ACC_23_BIT, HK_DIV_IGNORE>(a);
        jac->setEffMass(invJacFactorSr);
    }
}
}   // namespace f4m_1419de280
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419de9e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419de9e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
namespace hkpJacobianSchemaInfo { struct StableBallSocket {}; }
class hkpStableBallSocketSchema : public hkpJacobianSchemaInfo::StableBallSocket
{
public:
    void setArms(hkVector4f const& vArmA, hkVector4f const& vArmB);
    hkVector4f m_data0;
    hkVector4f m_armVecA;
    hkVector4f m_armVecB;
    hkVector4f m_data1;
};
// src: PC_PDB_2019 0x1419de9e0
void hkpStableBallSocketSchema::setArms(hkVector4f const& vArmA, hkVector4f const& vArmB)
{
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
    const hkVector4f big = hkVector4f::getConstant<HK_QUADREAL_1000>();
    const hkSimdFloat32 dA = vArmA.lengthSquared<3>();
    const hkSimdFloat32 dB = vArmB.lengthSquared<3>();
    const hkVector4fComparison cmpA = dA.greater(eps);
    const hkVector4fComparison cmpB = dB.greater(eps);
    const hkSimdFloat32 invArmLenA = dA.sqrtInverse();
    const hkSimdFloat32 invArmLenB = dB.sqrtInverse();
    const hkSimdFloat32 armLenA = invArmLenA * dA;
    const hkSimdFloat32 armLenB = invArmLenB * dB;
    hkVector4f armA; armA.setMul(vArmA, invArmLenA);
    hkVector4f armB; armB.setMul(vArmB, invArmLenB);
    armA.setSelect(cmpA, armA, big);
    armB.setSelect(cmpB, armB, big);
    m_armVecA.setXYZ_W(armA, armLenA);
    m_armVecB.setXYZ_W(armB, armLenB);
}
}   // namespace f4m_1419de9e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419deb40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419deb40 {
#define HK_DISABLE_MATH_CONSTRUCTORS
namespace hkpJacobianSchemaInfo { struct StableStiffSpring {}; }
class hkpStableStiffSpringSchema : public hkpJacobianSchemaInfo::StableStiffSpring
{
public:
    void setArms(hkVector4f const& vArmA, hkVector4f const& vArmB);
    hkVector4f m_data0;
    hkVector4f m_armVecA;
    hkVector4f m_armVecB;
};
// src: PC_PDB_2019 0x1419deb40
void hkpStableStiffSpringSchema::setArms(hkVector4f const& vArmA, hkVector4f const& vArmB)
{
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    const hkVector4f big = hkVector4f::getConstant<HK_QUADREAL_1000>();
    const hkSimdFloat32 armLenA = vArmA.length<3>();
    const hkSimdFloat32 armLenB = vArmB.length<3>();
    const hkVector4fComparison cmpA = armLenA.greater(eps);
    const hkVector4fComparison cmpB = armLenB.greater(eps);
    hkSimdFloat32 invArmLenA; invArmLenA.setReciprocal(armLenA);
    hkSimdFloat32 invArmLenB; invArmLenB.setReciprocal(armLenB);
    hkVector4f armA; armA.setMul(vArmA, invArmLenA);
    hkVector4f armB; armB.setMul(vArmB, invArmLenB);
    armA.setSelect(cmpA, armA, big);
    armB.setSelect(cmpB, armB, big);
    m_armVecA.setXYZ_W(armA, armLenA);
    m_armVecB.setXYZ_W(armB, armLenB);
}
}   // namespace f4m_1419deb40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419dee60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419dee60 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
// src: PC_PDB_2019 0x1419dee60
// src: Havok 2014.1 SDK hkQuaternionf.inl (setAndNormalize); layout from pack.json
// ref: Ghidra decompile of the Havok 2014 prebuilt hkpInternal (release)
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpDeformableAngSchema
{
public:
	hkVector4f m_yieldStrengthDiag;
	hkVector4f m_yieldStrengthOffDiag;
	hkVector4f m_ultimateStrengthDiag;
	hkVector4f m_ultimateStrengthOffDiag;
	hkQuaternionf m_coreFromPivotA;
	hkQuaternionf m_coreFromPivotB;
	hkQuaternionf m_pivotFromOffsetA;
	hkQuaternionf m_pivotFromOffsetB;
	void setPivots(const hkRotationf& pivotLocalA, const hkRotationf& pivotLocalB);
};

void hkpDeformableAngSchema::setPivots(const hkRotationf& pivotLocalA, const hkRotationf& pivotLocalB)
{
	m_coreFromPivotA.setAndNormalize(pivotLocalA);
	m_coreFromPivotB.setAndNormalize(pivotLocalB);
}
}   // namespace f4m_1419dee60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
