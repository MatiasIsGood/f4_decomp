// src/f4staging/f4blk_1419e0000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419e8100
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419e8100 {
// src: PC_PDB_2019 0x1419e8100 (hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema,
// Havok/Physics/ConstraintSolver/Constraint/Bilateral/hkp1dBilateralConstraintBuildJacobian.cpp)
// layouts: Havok 2013.2 SDK Physics/ConstraintSolver/Accumulator/hkpVelocityAccumulator.h:69-114,181-184,
// Physics/ConstraintSolver/Constraint/hkpConstraintQueryIn.h:20-50,
// Physics/ConstraintSolver/Constraint/Bilateral/hkp1dBilateralConstraintInfo.h:16-32,179,
// Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h:49-62
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkpVelocityAccumulator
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

class hkpConstraintQueryIn
{
public:
    char m_head[0x20];
    float m_rhsFactor;
    float m_virtMassFactor;
    char m_pad28[0x8];
    const hkpVelocityAccumulator* m_bodyA;
    const hkpVelocityAccumulator* m_bodyB;
};

struct hkp1dLinearBilateralConstraintInfo
{
    hkVector4f m_pivotA;
    hkVector4f m_pivotB;
    hkVector4f m_constrainedDofW;
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];
};

// Descriptive helper name (factored out for inverse effective mass calculation)
__forceinline hkSimdFloat32 calcInvEff(hkVector4fParameter rotA, hkVector4fParameter rotB, hkVector4fParameter invA, hkVector4fParameter invB)
{
    hkVector4f sqA; sqA.setMul(rotA, rotA); sqA.mul(invA);
    hkVector4f sq; sq.setMul(rotB, rotB); sq.mul(invB);
    hkVector4f lin; lin.setAdd(invA, invB);
    lin.setMax(lin, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    sq.add(sqA);
    sq.setW(lin);
    return sq.horizontalAdd<4>();
}

// src: PC_PDB_2019 0x1419e8100
void hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema(const hkp1dLinearBilateralConstraintInfo& info, const hkpConstraintQueryIn& in, hkp1Lin2AngJacobian* __restrict jac, float customRhs)
{
    const hkpVelocityAccumulator* bodyA = in.m_bodyA;
    const hkpVelocityAccumulator* bodyB = in.m_bodyB;
    const float virtMassF = in.m_virtMassFactor;
    jac->m_linear0 = info.m_constrainedDofW;

    hkVector4f armA; armA.setSub(info.m_pivotA, bodyA->getCenterOfMassInWorld());
    hkVector4f armB; armB.setSub(info.m_pivotA, bodyB->getCenterOfMassInWorld());
    hkVector4f angA; angA.setCross(armA, info.m_constrainedDofW);
    hkVector4f angB; angB.setCross(info.m_constrainedDofW, armB);

    hkVector4f rotA; rotA._setRotatedDir(bodyA->getRotation(), angA);
    hkVector4f rotB; rotB._setRotatedDir(bodyB->getRotation(), angB);

    hkSimdFloat32 invEff = calcInvEff(rotA, rotB, bodyA->m_invMasses, bodyB->m_invMasses);
    jac->m_angular[1].setXYZ_W(rotB, invEff);
    hkSimdFloat32 virtMass; virtMass.setFromFloat(virtMassF);
    virtMass.div(invEff);
    jac->m_angular[0].setXYZ_W(rotA, virtMass);
    jac->m_linear0(3) = customRhs * in.m_rhsFactor;
}
}   // namespace f4m_1419e8100
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419e8260
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419e8260 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" const float DAT_142c48d60; // DAT_142c48d60
extern "C" const float DAT_142c4b18c; // DAT_142c4b18c

// src: Havok 2014.1.0 SDK, hkpVelocityAccumulator.h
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

    const hkRotationf& getCoreFromWorldMatrix() const { return reinterpret_cast<const hkRotationf&>(m_scratch0); }
    const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
};

// src: PDB 1.10.155 (class hkp1Lin2AngJacobian: m_linear0 and m_angular at their offsets, the size, 0x30, and the member names getDiag, setEffMass, setUserValue and setRHS); the Havok 2013.2.0 SDK's hkpJacobianElement.h declares m_linear0, m_angular and setRHS and spells the other three getInvJacDiag, setInvJacDiag and setAngularRhs
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(mA.m_invMasses);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(mB.m_invMasses);
        hkVector4f linMass; linMass.setAdd(mA.m_invMasses, mB.m_invMasses);
        linMass.setMax(linMass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        mass1.add(mass0);
        mass1.setW(linMass);
        return mass1.horizontalAdd<4>();
    }
    void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }
    void setRHS(hkSimdFloat32Parameter v) { m_linear0.setW(v); }
};

// src: PDB 1.10.155 (class hkpConstraintQueryIn: m_bodyA and m_bodyB at 0x30 and 0x38; the first 0x30 bytes are the base hkpConstraintQueryStepInfo, written flat here with m_subStepDeltaTime, m_microStepDeltaTime, m_rhsFactor and m_virtMassFactor at 0x00, 0x04, 0x20 and 0x24 and padding between; the members from 0x40 on are left out)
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

// src: PDB 1.10.155 (class hkpJacobianSchema, declared only)
class hkpJacobianSchema;

// src: PDB 1.10.155 (class hkpConstraintQueryOut: m_jacobianSchemas at 0x00; the PDB's m_constraintRuntime and m_constraintRuntimeInMainMemory at 0x08 and 0x10 are left out)
class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
};

// src: Havok 2013.2.0 SDK, hkp1dBilateralConstraintInfo.h
class hkp1dLinearBilateralConstraintInfo
{
public:
    hkVector4f m_pivotA;                   // 0x00
    hkVector4f m_pivotB;                   // 0x10
    hkVector4f m_constrainedDofW;          // 0x20
};

// src: Havok 2013.2.0 SDK, hkp1dBilateralConstraintInfo.h
class hkp1dLinearBilateralUserTauConstraintInfo : public hkp1dLinearBilateralConstraintInfo
{
public:
    hkPadSpu<hkReal> m_tau;                // 0x30
    hkPadSpu<hkReal> m_damping;            // 0x34
};

// ours: the schema this function writes, built from the offsets it touches (the PDB has no such type): m_jac at 0x00, m_tau at 0x30, m_damping at 0x34
class hkp1dLinearBilateralUserTauSchema
{
public:
    hkp1Lin2AngJacobian m_jac;             // 0x00
    hkReal m_tau;                          // 0x30
    hkReal m_damping;                      // 0x34
};

namespace hkJacobianBuilder
{
    // ours: the two-pivot form (the game's hkJacobianBuilder::buildLinearJacobian takes one position); forced inline because the text differs without it (measured on both flag sets)
    __forceinline void buildLinearJacobianTwoPivots(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, const hkVector4f& positionA, const hkVector4f& positionB, const hkVector4f& direction, float invJacFactor, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(positionA, opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(positionB, opaB->getCenterOfMassInWorld());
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

// src: PC_PDB_2019 0x1419e8260
void hk1dLinearBilateralConstraintUserTauBuildJacobian(const hkp1dLinearBilateralUserTauConstraintInfo& info, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
{
    hkp1dLinearBilateralUserTauSchema* __restrict sc = reinterpret_cast<hkp1dLinearBilateralUserTauSchema*>(out.m_jacobianSchemas.val()); // __restrict: the text differs without it (measured on both flag sets)
    const hkpVelocityAccumulator* accuA = in.m_bodyA;
    const hkpVelocityAccumulator* accuB = in.m_bodyB;
    const hkpVelocityAccumulator* const* ppAccuA = &accuA; // Q14: pointer to accuA, kept for the bytes (the PDB lists no such local); 462 B with it and 462 B without, the same size, where the two accumulator registers swap places without it
    hkJacobianBuilder::buildLinearJacobianTwoPivots(*ppAccuA, accuB, info.m_pivotA, info.m_pivotB, info.m_constrainedDofW, DAT_142c48d60, &sc->m_jac);

    hkVector4f rel; rel.setSub(info.m_pivotB, info.m_pivotA);
    sc->m_jac.setRHS(rel.dot<3>(info.m_constrainedDofW) * hkSimdFloat32::fromFloat(in.m_rhsFactor.ref()));

    const hkReal x = reinterpret_cast<hkReal*>(sc)[0] + 1.192092896e-07f;
    reinterpret_cast<hkReal*>(sc)[0] = x;
    *reinterpret_cast<hkUint8*>(sc) = 7;
    sc->m_tau = info.m_tau;
    sc->m_damping = info.m_damping;
    hkp1dLinearBilateralUserTauSchema* s2 = reinterpret_cast<hkp1dLinearBilateralUserTauSchema*>(out.m_jacobianSchemas.val());
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(s2 + 1);
}
}   // namespace f4m_1419e8260
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419e8440
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419e8440 {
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

class hkp1dAngularBilateralConstraintInfo
{
public:
    hkVector4f m_zeroErrorAxisAinW;         // 0x00
    hkVector4f m_constrainedDofW;           // 0x10
    hkVector4f m_perpZeroErrorAxisBinW;     // 0x20
};

class hkp2AngJacobian
{
public:
    hkVector4f m_angular[2];
    hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(mA.m_invMasses);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(mB.m_invMasses);
        mass1.add(mass0);
        hkSimdFloat32 diag = mass1.horizontalAdd<3>();
        diag.add(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        return diag;
    }
    void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
};

class hkpJacobian1dAngularSchema
{
public:
    hkp2AngJacobian m_jac;                  // 0x00
    enum { SCHEMA_TYPE = 12 };
};

namespace hkJacobianBuilder
{
    __forceinline void buildAngularJacobianTwoPivots(const hkpVelocityAccumulator* opaB, const hkpVelocityAccumulator* opaA, const hkVector4f& direction, float invJacFactor, hkp2AngJacobian* __restrict jac)
    {
        hkVector4f negDirection; negDirection.setNeg<4>(direction);
        jac->m_angular[0]._setRotatedDir(opaA->getCoreFromWorldMatrix(), direction);
        jac->m_angular[1]._setRotatedDir(opaB->getCoreFromWorldMatrix(), negDirection);
        const hkSimdFloat32 diag = jac->getDiag(*opaA, *opaB);
        hkSimdFloat32 invJacFactorSr; invJacFactorSr.setFromFloat(invJacFactor);
        invJacFactorSr.div<HK_ACC_23_BIT, HK_DIV_IGNORE>(diag);
        jac->setEffMass(invJacFactorSr);
    }
}

// src: PC_PDB_2019 0x1419e8440
void hk1dAngularBilateralConstraintBuildJacobian(const hkp1dAngularBilateralConstraintInfo& info, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
{
    hkpJacobian1dAngularSchema* __restrict sc = reinterpret_cast<hkpJacobian1dAngularSchema*>(out.m_jacobianSchemas.val());
    const hkpVelocityAccumulator* accuA = in.m_bodyA;
    const hkpVelocityAccumulator* accuB = in.m_bodyB;

    hkJacobianBuilder::buildAngularJacobianTwoPivots(accuB, accuA, info.m_constrainedDofW, in.m_virtMassFactor.ref(), &sc->m_jac);
    hkVector4f perpDot; perpDot.setMul(info.m_perpZeroErrorAxisBinW, info.m_zeroErrorAxisAinW);
    hkSimdFloat32 rhs; rhs.setFromFloat(in.m_rhsFactor);
    rhs.mul(-perpDot.horizontalAdd<3>());
    sc->m_jac.m_angular[1].setW(rhs);

    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(sc + 1);
    const hkReal x = reinterpret_cast<hkReal*>(sc)[0] + 1.192092896e-07f;
    reinterpret_cast<hkReal*>(sc)[0] = x;
    *reinterpret_cast<hkUint8*>(sc) = hkpJacobian1dAngularSchema::SCHEMA_TYPE;
}
}   // namespace f4m_1419e8440
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419e85a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419e85a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, hkpVelocityAccumulator.h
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

    const hkRotationf& getCoreFromWorldMatrix() const { return reinterpret_cast<const hkRotationf&>(m_scratch0); }
    const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
};

// src: Havok 2013.2.0 SDK, hkpJacobianElement.h / PDB 1.10.155
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(mA.m_invMasses);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(mB.m_invMasses);
        hkVector4f linMass; linMass.setAdd(mA.m_invMasses, mB.m_invMasses);
        linMass.setMax(linMass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        mass1.add(mass0);
        mass1.setW(linMass);
        return mass1.horizontalAdd<4>();
    }
    void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }
    void setRHS(hkSimdFloat32Parameter v) { m_linear0.setW(v); }
};

// src: Havok 2013.2.0 SDK, hkpConstraintQueryIn.h / PDB 1.10.155
class hkpConstraintQueryIn
{
public:
    hkReal m_subStepDeltaTime;              // 0x00
    hkReal m_microStepDeltaTime;            // 0x04
    hkReal m_subStepInvDeltaTime;           // 0x08
    hkReal m_frameDeltaTime;                // 0x0c
    hkReal m_frameInvDeltaTime;             // 0x10
    hkReal m_invNumSteps;                   // 0x14
    hkReal m_invNumStepsTimesMicroSteps;    // 0x18
    hkReal m_maxConstraintViolationSqrd;    // 0x1c
    hkPadSpu<hkReal> m_rhsFactor;           // 0x20
    hkPadSpu<hkReal> m_virtMassFactor;      // 0x24
    hkReal m_frictionRhsFactor;             // 0x28
    hkReal m_unk2c;                         // 0x2c
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyA;   // 0x30
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyB;   // 0x38
};

class hkpJacobianSchema;

// src: Havok 2013.2.0 SDK, hkpConstraintQueryOut.h / PDB 1.10.155
class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
};

// src: Havok 2013.2.0 SDK, hkp1dBilateralConstraintInfo.h
class hkp1dLinearLimitConstraintInfo
{
public:
    hkVector4f m_pivotA;                   // 0x00
    hkVector4f m_pivotB;                   // 0x10
    hkVector4f m_constrainedDofW;          // 0x20
    hkPadSpu<hkReal> m_min;                // 0x30
    hkPadSpu<hkReal> m_max;                // 0x34
};

// src: Havok 2014.1.0 SDK, hkpJacobianDefinitions.h
class hkpJacobian1dLinearLimitsSchema
{
public:
    hkp1Lin2AngJacobian m_jac;             // 0x00
    hkReal m_min;                          // 0x30
    hkReal m_max;                          // 0x34
    hkReal m_pad38;                        // 0x38
    hkReal m_pad3c;                        // 0x3c
};

namespace hkJacobianBuilder
{
    __forceinline void buildLinearJacobianTwoPivots(const hkpVelocityAccumulator* opaB, const hkpVelocityAccumulator* opaA, const hkVector4f& positionA, const hkVector4f& positionB, const hkVector4f& direction, float invJacFactor, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(positionA, opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(positionB, opaB->getCenterOfMassInWorld());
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

// src: PC_PDB_2019 0x1419e85a0
extern "C" void hk1dLinearLimitBuildJacobian(const hkp1dLinearLimitConstraintInfo& info, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
{
    hkpJacobian1dLinearLimitsSchema* __restrict sc = reinterpret_cast<hkpJacobian1dLinearLimitsSchema*>(out.m_jacobianSchemas.val()); // Q14: __restrict keeps angular stores across pivot loads
    const hkpVelocityAccumulator* accuB = in.m_bodyB;
    const hkpVelocityAccumulator* accuA = in.m_bodyA;
    hkJacobianBuilder::buildLinearJacobianTwoPivots(accuB, accuA, info.m_pivotA, info.m_pivotB, info.m_constrainedDofW, in.m_virtMassFactor.ref(), &sc->m_jac);

    hkVector4f rel; rel.setSub(info.m_pivotB, info.m_pivotA);
    sc->m_jac.setRHS(rel.dot<3>(info.m_constrainedDofW) * hkSimdFloat32::fromFloat(in.m_rhsFactor.ref()));

    const hkReal negRhs = -in.m_rhsFactor;
    const hkReal maxVal = hkSimdFloat32::fromFloat(info.m_max.ref()).getReal(); // Q14: load via hkSimdFloat32::fromFloat().getReal() so mulss keeps min/max as destination operands without extra movaps
    const hkReal minVal = hkSimdFloat32::fromFloat(info.m_min.ref()).getReal();
    const hkReal x = reinterpret_cast<hkReal*>(sc)[0] + 1.192092896e-07f; // Q14: schema type-tag bias read scheduled before m_max store
    sc->m_min = minVal * negRhs;
    sc->m_max = maxVal * negRhs;
    reinterpret_cast<hkReal*>(sc)[0] = x;
    *reinterpret_cast<hkUint8*>(sc) = 8;
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(sc + 1);
}
}   // namespace f4m_1419e85a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419e8790
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419e8790 {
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
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(mA.m_invMasses);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(mB.m_invMasses);
        hkVector4f linMass; linMass.setAdd(mA.m_invMasses, mB.m_invMasses);
        linMass.setMax(linMass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        mass1.add(mass0);
        mass1.setW(linMass);
        return mass1.horizontalAdd<4>();
    }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }
    __forceinline void setRHS(hkSimdFloat32Parameter v) { m_linear0.setW(v); }
};

struct hkpSolverResults
{
    hkReal m_impulseApplied;
    hkReal m_internalSolverData;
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

class hkp1dLinearFrictionInfo
{
public:
    hkVector4f m_pivot;                     // 0x00
    hkVector4f m_constrainedDofW;           // 0x10
    hkPadSpu<hkReal> m_maxFrictionForce;    // 0x20
    hkPadSpu<hkpSolverResults*> m_lastSolverResults; // 0x28
};

class hkp1dLinearFrictionSchema
{
public:
    hkp1Lin2AngJacobian m_jac;              // 0x00
    hkReal m_maxFrictionForce;              // 0x30
    hkReal m_pad[3];
    enum { SCHEMA_TYPE = 9 };
};

namespace hkJacobianBuilder
{
    __forceinline void buildLinearJacobian(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, const hkVector4f& position, const hkVector4f& direction, float invJacFactor, hkp1Lin2AngJacobian* __restrict jac)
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

// src: PC_PDB_2019 0x1419e8790
void hk1dLinearFrictionBuildJacobian(const hkp1dLinearFrictionInfo& info, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
{
    hkp1dLinearFrictionSchema* __restrict sc = reinterpret_cast<hkp1dLinearFrictionSchema*>(out.m_jacobianSchemas.val());
    const hkpVelocityAccumulator* accuA = in.m_bodyA;
    const hkpVelocityAccumulator* accuB = in.m_bodyB;
    hkJacobianBuilder::buildLinearJacobian(accuA, accuB, info.m_pivot, info.m_constrainedDofW, in.m_virtMassFactor, &sc->m_jac);

    const hkpSolverResults* sr = info.m_lastSolverResults;
    sc->m_jac.m_linear0(3) = sr->m_internalSolverData * in.m_rhsFactor;
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(sc + 1);
    const hkReal x = reinterpret_cast<hkReal*>(sc)[0] + 1.192092896e-07f;
    const hkReal f = info.m_maxFrictionForce * in.m_microStepDeltaTime;
    sc->m_maxFrictionForce = f;
    reinterpret_cast<hkReal*>(sc)[0] = x;
    *reinterpret_cast<hkUint8*>(sc) = hkp1dLinearFrictionSchema::SCHEMA_TYPE;
}
}   // namespace f4m_1419e8790
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419e89f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419e89f0 {
// src: PC_PDB_2019 0x1419e89f0 (hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema_inline,
// Havok/Physics/ConstraintSolver/Constraint/Bilateral/hkp1dBilateralConstraintBuildJacobian.cpp:98-106);
// layouts: Havok 2013.2 SDK Physics/ConstraintSolver/Accumulator/hkpVelocityAccumulator.h:69-114,181-184,
// Physics/ConstraintSolver/Constraint/hkpConstraintQueryIn.h:20-50,
// Physics/ConstraintSolver/Constraint/Bilateral/hkp1dBilateralConstraintInfo.h:16-32,179,
// Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h:49-62
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkpVelocityAccumulator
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

class hkpConstraintQueryIn
{
public:
    char m_head[0x20];
    float m_rhsFactor;
    float m_virtMassFactor;
    char m_pad28[0x8];
    const hkpVelocityAccumulator* m_bodyA;
    const hkpVelocityAccumulator* m_bodyB;
};

struct hkp1dLinearBilateralConstraintInfo
{
    hkVector4f m_pivotA;
    hkVector4f m_pivotB;
    hkVector4f m_constrainedDofW;
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];
};

void hk1dLinearBilateralConstraintBuildJacobianWithCustomRhs_noSchema_inline(const hkp1dLinearBilateralConstraintInfo& info, const hkpConstraintQueryIn& in, hkp1Lin2AngJacobian* __restrict jac, float customRhs)
{
    const hkpVelocityAccumulator* bodyA = in.m_bodyA;
    const hkpVelocityAccumulator* bodyB = in.m_bodyB;
    const float virtMassF = in.m_virtMassFactor;
    jac->m_linear0 = info.m_constrainedDofW;

    hkVector4f armA; armA.setSub(info.m_pivotA, bodyA->getCenterOfMassInWorld());
    hkVector4f armB; armB.setSub(info.m_pivotA, bodyB->getCenterOfMassInWorld());
    hkVector4f angA; angA.setCross(armA, info.m_constrainedDofW);
    hkVector4f angB; angB.setCross(info.m_constrainedDofW, armB);

    hkVector4f rotA; rotA._setRotatedDir(bodyA->getRotation(), angA);
    hkVector4f rotB; rotB._setRotatedDir(bodyB->getRotation(), angB);

    hkVector4f sq; sq.setMul(rotB, rotB); sq.mul(bodyB->m_invMasses);
    hkVector4f sqA; sqA.setMul(rotA, rotA); sqA.mul(bodyA->m_invMasses);
    hkVector4f lin; lin.setAdd(bodyA->m_invMasses, bodyB->m_invMasses);
    lin.setMax(lin, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    sq.add(sqA);
    sq.setW(lin);
    hkSimdFloat32 invEff = sq.horizontalAdd<4>();
    jac->m_angular[1].setXYZ_W(rotB, invEff);
    hkSimdFloat32 virtMass; virtMass.setFromFloat(virtMassF);
    virtMass.div(invEff);
    jac->m_angular[0].setXYZ_W(rotA, virtMass);
    jac->m_linear0(3) = customRhs * in.m_rhsFactor;
}
}   // namespace f4m_1419e89f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
