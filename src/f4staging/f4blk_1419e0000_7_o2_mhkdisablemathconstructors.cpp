// src/f4staging/f4blk_1419e0000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419e7d90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419e7d90 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;                 // 0x00
    hkUint8 m_context;              // 0x01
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
        const hkVector4f invA = mA.m_invMasses;
        const hkVector4f invB = mB.m_invMasses;
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(invA);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(invB);
        hkVector4f linMass; linMass.setAdd(invA, invB);
        linMass.setMax(linMass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        mass1.add(mass0);
        mass1.setW(linMass);
        return mass1.horizontalAdd<4>();
    }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }
    __forceinline void setRHS(hkSimdFloat32Parameter v) { m_linear0.setW(v); }
};

class hkpConstraintQueryIn
{
public:
    hkReal m_subStepDeltaTime;              // 0x00
    hkReal m_microStepDeltaTime;            // 0x04
    hkReal m_unk08[6];                      // 0x08
    hkPadSpu<hkReal> m_rhsFactor;           // 0x20
    hkPadSpu<hkReal> m_virtMassFactor;      // 0x24
    hkReal m_unk28[2];                      // 0x28
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyA;   // 0x30
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyB;   // 0x38
};

class hkpJacobianSchema;

class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
};

class hkp1dLinearBilateralConstraintInfo
{
public:
    hkVector4f m_pivotA;                   // 0x00
    hkVector4f m_pivotB;                   // 0x10
    hkVector4f m_constrainedDofW;          // 0x20
};

class hkpJacobian1dBilateralSchema
{
public:
    hkp1Lin2AngJacobian m_jac;            // 0x00
    enum { SCHEMA_TYPE = 5 };
};

namespace hkJacobianBuilder
{
    __forceinline void buildLinearJacobian(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, const hkVector4f& position, const hkVector4f& direction, float invJacFactor, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(position, opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(position, opaB->getCenterOfMassInWorld());
        hkVector4f cross0; cross0.setCross(massCenterRelative0, direction);
        hkVector4f cross1;
        {
            const hkQuadFloat32 products0 = _mm_mul_ps(direction.m_quad, _mm_shuffle_ps(massCenterRelative1.m_quad, massCenterRelative1.m_quad, 0xc9));
            const hkQuadFloat32 products1 = _mm_mul_ps(massCenterRelative1.m_quad, _mm_shuffle_ps(direction.m_quad, direction.m_quad, 0xc9));
            const hkQuadFloat32 diff = _mm_sub_ps(products0, products1);
            cross1.m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
        }
        jac->m_angular[0]._setRotatedDir(opaA->getCoreFromWorldMatrix(), cross0);
        jac->m_angular[1]._setRotatedDir(opaB->getCoreFromWorldMatrix(), cross1);
        const hkSimdFloat32 a = jac->getDiag(*opaA, *opaB);
        jac->setUserValue(a);
        hkSimdFloat32 invJacFactorSr; invJacFactorSr.setFromFloat(invJacFactor);
        invJacFactorSr.div<HK_ACC_23_BIT, HK_DIV_IGNORE>(a);
        jac->setEffMass(invJacFactorSr);
    }
}

// src: PC_PDB_2019 0x1419e7d90
void hk1dLinearBilateralConstraintBuildJacobian(const hkp1dLinearBilateralConstraintInfo& info, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
{
    hkpJacobian1dBilateralSchema* __restrict sc = reinterpret_cast<hkpJacobian1dBilateralSchema*>(out.m_jacobianSchemas.val());
    const hkpVelocityAccumulator* accuB = in.m_bodyB;
    const float virtMassFactor = in.m_virtMassFactor;
    const hkpVelocityAccumulator* accuA = in.m_bodyA;
    hkJacobianBuilder::buildLinearJacobian(accuA, accuB, info.m_pivotA, info.m_constrainedDofW, virtMassFactor, &sc->m_jac);

    hkVector4f relA; relA.setSub(info.m_pivotA, info.m_pivotA);
    hkSimdFloat32 fA = hkSimdFloat32::fromFloat(in.m_rhsFactor.ref());
    sc->m_jac.setRHS(relA.dot<3>(info.m_constrainedDofW) * fA);

    hkVector4f relB = info.m_pivotB;
    relB.sub(info.m_pivotA);
    const hkSimdFloat32 dotB = relB.dot<3>(info.m_constrainedDofW);
    hkSimdFloat32 fB; fB.setFromFloat(in.m_rhsFactor);
    sc->m_jac.setRHS(dotB * fB);

    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(sc + 1);
    const hkReal x = reinterpret_cast<hkReal*>(sc)[0] + 1.192092896e-07f;
    reinterpret_cast<hkReal*>(sc)[0] = x;
    *reinterpret_cast<hkUint8*>(sc) = hkpJacobian1dBilateralSchema::SCHEMA_TYPE;
}
}   // namespace f4m_1419e7d90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419e7f80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419e7f80 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif


class hkpVelocityAccumulator_1419e7f80
{
public:
    char m_head[0x30];
    hkVector4f m_invMasses;
    hkVector4f m_scratch0;
    hkVector4f m_scratch1;
    hkVector4f m_scratch2;
    hkVector4f m_scratch3;
    const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
    const hkMatrix3f& getRotation() const { return *(const hkMatrix3f*)&m_scratch0; }
};

class hkpConstraintQueryIn_1419e7f80
{
public:
    char m_head[0x20];
    float m_rhsFactor;
    float m_virtMassFactor;
    char m_pad28[0x8];
    const hkpVelocityAccumulator_1419e7f80* m_bodyA;
    const hkpVelocityAccumulator_1419e7f80* m_bodyB;
};

struct hkp1dLinearBilateralConstraintInfo_1419e7f80
{
    hkVector4f m_pivotA;
    hkVector4f m_pivotB;
    hkVector4f m_constrainedDofW;
};

class hkp1Lin2AngJacobian_1419e7f80
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];
};

// src: PC_PDB_2019 0x1419e7f80
void hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs(const hkp1dLinearBilateralConstraintInfo_1419e7f80& info, const hkpConstraintQueryIn_1419e7f80& in, hkp1Lin2AngJacobian_1419e7f80*& out, float customRhs)
{
    const hkpVelocityAccumulator_1419e7f80* bodyB = in.m_bodyB;
    const float virtMassF = in.m_virtMassFactor;
    hkp1Lin2AngJacobian_1419e7f80* __restrict jac = out;
    jac->m_linear0 = info.m_constrainedDofW;

    const hkpVelocityAccumulator_1419e7f80* bodyA = in.m_bodyA;
    hkVector4f armA; armA.setSub(info.m_pivotA, bodyA->getCenterOfMassInWorld());
    hkVector4f armB; armB.setSub(info.m_pivotA, bodyB->getCenterOfMassInWorld());
    hkVector4f angA; angA.setCross(armA, info.m_constrainedDofW);
    hkVector4f angB; angB.setCross(info.m_constrainedDofW, armB);

    hkVector4f rotA; rotA._setRotatedDir(bodyA->getRotation(), angA);
    hkVector4f rotB; rotB._setRotatedDir(bodyB->getRotation(), angB);

    const hkVector4f& invB = bodyB->m_invMasses;
    hkVector4f sq; sq.setMul(rotB, rotB); sq.mul(invB);
    hkVector4f sqA; sqA.setMul(rotA, rotA); sqA.mul(bodyA->m_invMasses);
    sq.add(sqA);
    hkVector4f lin; lin.setAdd(bodyA->m_invMasses, invB);
    lin.setMax(lin, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    sq.setW(lin);
    hkSimdFloat32 invEff = sq.horizontalAdd<4>();
    jac->m_angular[1].setXYZ_W(rotB, invEff);
    hkSimdFloat32 virtMass; virtMass.setFromFloat(virtMassF);
    virtMass.div(invEff);
    jac->m_angular[0].setXYZ_W(rotA, virtMass);
    jac->m_linear0(3) = customRhs * in.m_rhsFactor;
    out = &jac[1];
    *(float*)jac = *(float*)jac + 1.1920929e-07f;
    *(uint8_t*)jac = 5;
}
}   // namespace f4m_1419e7f80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
