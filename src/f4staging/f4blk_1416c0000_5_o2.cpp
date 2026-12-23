// src/f4staging/f4blk_1416c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416c5870
namespace f4m_1416c5870 {
struct hknpSolverInfo
{
    hkReal m_tau;                                   // 0x00
    hkReal m_frictionTau;                           // 0x04
    hkUint8 pad08[0x08];
    hkSimdFloat32 m_damping;                        // 0x10
    hkSimdFloat32 m_deltaTime;                      // 0x20
    hkSimdFloat32 m_invDeltaTime;                   // 0x30
    hkSimdFloat32 m_subStepDeltaTime;               // 0x40
    hkSimdFloat32 m_subStepInvDeltaTime;            // 0x50
    hkSimdFloat32 m_distanceToLinearTim;            // 0x60
    hkSimdFloat32 m_linearTimToDistance;            // 0x70
    hkSimdFloat32 m_collisionTolerance;             // 0x80
    hkSimdFloat32 m_unitScale;                      // 0x90
    hkSimdFloat32 m_collisionAccuracy;              // 0xa0
    hkUint8 padB0[0x60];
    hkSimdFloat32 m_rhsFactor;                      // 0x110
    hkUint8 pad120[0x20];
};

struct hknpManifold
{
    hkUint8 pad00[0x10];
    hkVector4f m_normal;                            // 0x10
    hkUint8 pad20[0x10];
    hkReal m_distances[4];                          // 0x30
    hkUint8 pad40[0xc0];
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    template <int N, typename T>
    void buildLinearRhs(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, T* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss);

    // src: PC_PDB_2019 0x1416c5870
    template <>
    void buildLinearRhs<1, JacAngular>(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, JacAngular* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss)
    {
        hkSimdFloat32 distOffset; distOffset.load<1>(&distanceOffsets[pi]);
        hkSimdFloat32 prevRhs; prevRhs.load<1>(&prevFrameRhss[pi]);
        hkSimdFloat32 rhs; rhs.load<1>(&manifold.m_distances[pi]);
        hkVector4f angVel; angVel.setMul(ja->m_angular[0], prevAngVelA);
        hkVector4f linVel; linVel.setMul(manifold.m_normal, prevLinVelA);

        hkSimdFloat32 maxRecov = si.m_unitScale * si.m_deltaTime * linRecovVel;


        hkSimdFloat32 dpv0;
        if (!reset)
        {
            dpv0 = (linVel.horizontalAdd<3>() + angVel.horizontalAdd<3>()) * si.m_deltaTime + prevRhs;
        }
        else
        {
            dpv0 = prevRhs;
        }

        const hkSimdFloat32 minOffset = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();

        if (distOffset < minOffset || !(rhs > dpv0 - maxRecov))
        {
            const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            hkSimdFloat32 factor;
            if (!reset)
            {
                factor.setMin(expRecovVel * distOffset, maxRecov);
            }
            else
            {
                hkSimdFloat32 f; f.setMin(expRecovVel * rhs, maxRecov);
                factor.setMax(zero, f);
            }
            const hkSimdFloat32 lowRhs = rhs - factor;
            hkSimdFloat32 clamped; clamped.setMin(dpv0, zero);
            const hkSimdFloat32 limit = factor * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + maxRecov;
            const hkSimdFloat32 gap = rhs - distOffset;
            hkSimdFloat32 newOffset = distOffset + factor;
            const hkSimdFloat32 excess = clamped - gap;
            hkSimdFloat32 corr; corr.setSelect(limit.less(excess), excess, zero);
            newOffset = newOffset - corr;
            newOffset.setMax(newOffset, lowRhs);
            rhs = gap - factor;
            distOffset.setMin(newOffset, minOffset);
            rhs = rhs + corr;
        }

        distOffset.store<1>(&distanceOffsets[pi]);
        rhs.store<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 negRhsFactor = -si.m_rhsFactor;
        ja->m_angular[1].setW(negRhsFactor * rhs);
    }
}
}   // namespace f4m_1416c5870

// @f4 0x1416c5a40
namespace f4m_1416c5a40 {
struct hknpSolverInfo
{
    hkReal m_tau;                                   // 0x00
    hkReal m_frictionTau;                           // 0x04
    hkUint8 pad08[0x08];
    hkSimdFloat32 m_damping;                        // 0x10
    hkSimdFloat32 m_deltaTime;                      // 0x20
    hkSimdFloat32 m_invDeltaTime;                   // 0x30
    hkSimdFloat32 m_subStepDeltaTime;               // 0x40
    hkSimdFloat32 m_subStepInvDeltaTime;            // 0x50
    hkSimdFloat32 m_distanceToLinearTim;            // 0x60
    hkSimdFloat32 m_linearTimToDistance;            // 0x70
    hkSimdFloat32 m_collisionTolerance;             // 0x80
    hkSimdFloat32 m_unitScale;                      // 0x90
    hkSimdFloat32 m_collisionAccuracy;              // 0xa0
    hkUint8 padB0[0x60];
    hkSimdFloat32 m_rhsFactor;                      // 0x110
    hkUint8 pad120[0x20];
};

struct hknpManifold
{
    hkUint8 pad00[0x10];
    hkVector4f m_normal;                            // 0x10
    hkUint8 pad20[0x10];
    hkReal m_distances[4];                          // 0x30
    hkUint8 pad40[0xc0];
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    template <int N, typename T>
    void buildLinearRhs(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, T* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss);

    // src: PC_PDB_2019 0x1416c5a40
    template <>
    void buildLinearRhs<0, JacAngular>(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, JacAngular* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss)
    {
        hkVector4f dv; dv.setSub(prevLinVelA, prevLinVelB);
        hkVector4f angVel; angVel.setMul(ja->m_angular[0], prevAngVelA);
        hkSimdFloat32 distOffset; distOffset.load<1>(&distanceOffsets[pi]);
        hkSimdFloat32 prevRhs; prevRhs.load<1>(&prevFrameRhss[pi]);
        hkVector4f angVelB; angVelB.setMul(ja->m_angular[1], prevAngVelB);
        angVel.setAdd(angVelB, angVel);
        hkVector4f linVel; linVel.setMul(manifold.m_normal, dv);
        hkSimdFloat32 rhs; rhs.load<1>(&manifold.m_distances[pi]);

        hkSimdFloat32 maxRecov = si.m_unitScale * si.m_deltaTime * linRecovVel;



        hkSimdFloat32 dpv0;
        if (!reset)
        {
            dpv0 = (linVel.horizontalAdd<3>() + angVel.horizontalAdd<3>()) * si.m_deltaTime + prevRhs;
        }
        else
        {
            dpv0 = prevRhs;
        }

        const hkSimdFloat32 minOffset = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();

        if (distOffset < minOffset || !(rhs > dpv0 - maxRecov))
        {
            const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            hkSimdFloat32 factor;
            if (!reset)
            {
                factor.setMin(expRecovVel * distOffset, maxRecov);
            }
            else
            {
                hkSimdFloat32 f; f.setMin(expRecovVel * rhs, maxRecov);
                factor.setMax(zero, f);
            }
            const hkSimdFloat32 lowRhs = rhs - factor;
            hkSimdFloat32 clamped; clamped.setMin(dpv0, zero);
            const hkSimdFloat32 limit = factor * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + maxRecov;
            const hkSimdFloat32 gap = rhs - distOffset;
            hkSimdFloat32 newOffset = distOffset + factor;
            const hkSimdFloat32 excess = clamped - gap;
            hkSimdFloat32 corr; corr.setSelect(limit.less(excess), excess, zero);
            newOffset = newOffset - corr;
            newOffset.setMax(newOffset, lowRhs);
            rhs = gap - factor;
            distOffset.setMin(newOffset, minOffset);
            rhs = rhs + corr;
        }

        distOffset.store<1>(&distanceOffsets[pi]);
        rhs.store<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 negRhsFactor = -si.m_rhsFactor;
        ja->m_angular[1].setW(negRhsFactor * rhs);
    }
}
}   // namespace f4m_1416c5a40

// @f4 0x1416c5c40
namespace f4m_1416c5c40 {
namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5c40
    template <>
    void buildPairEffMass<1, JacAngular>(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        JacAngular* __restrict ja0,
        JacAngular* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1; effm1.setMul(angA1, invInertiaA);
        hkVector4f sm = invInertiaA;
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }
}
}   // namespace f4m_1416c5c40

// @f4 0x1416c5d50
namespace f4m_1416c5d50 {
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int N, typename T>
    void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5d50
    template <>
    void buildPairEffMass<1, hkp1Lin2AngJacobian>(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkp1Lin2AngJacobian* __restrict ja0,
        hkp1Lin2AngJacobian* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1; effm1.setMul(angA1, invInertiaA);
        hkVector4f sm = invInertiaA;
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }
}
}   // namespace f4m_1416c5d50

// @f4 0x1416c5e60
namespace f4m_1416c5e60 {
namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5e60
    template <>
    void buildPairEffMass<0, JacAngular>(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        JacAngular* __restrict ja0,
        JacAngular* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
        hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
        angB0.mul(invInertiaB);
        effm0.add(angB0);
        hkVector4f effm1; effm1.setMul(angA1, invInertiaA);
        angB1.mul(invInertiaB);
        effm1.add(angB1);
        hkVector4f sm; sm.setAdd(invInertiaA, invInertiaB);
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }
}
}   // namespace f4m_1416c5e60

// @f4 0x1416c5fa0
namespace f4m_1416c5fa0 {
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int T, class Jacobian>
    void buildPairEffMass(
        hkVector4f const& invInertiaA,
        hkVector4f const& invInertiaB,
        hkSimdFloat32 const& effmFactor,
        Jacobian* __restrict ja0,
        Jacobian* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5fa0
    template <>
    void buildPairEffMass<0, hkp1Lin2AngJacobian>(
        hkVector4f const& invInertiaA,
        hkVector4f const& invInertiaB,
        hkSimdFloat32 const& effmFactor,
        hkp1Lin2AngJacobian* __restrict ja0,
        hkp1Lin2AngJacobian* __restrict ja1)
    {
        hkVector4f angA0;
        angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]);
        angA0.zeroComponent<3>();
        angA0.mul(invInertiaA);

        hkVector4f angB0;
        angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]);
        angB0.zeroComponent<3>();
        angB0.mul(invInertiaB);

        hkVector4f angA1;
        angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]);
        angA1.zeroComponent<3>();
        angA1.mul(invInertiaA);

        hkVector4f angB1;
        angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]);
        angB1.zeroComponent<3>();
        angB1.mul(invInertiaB);

        hkVector4f effm0 = angB0;
        effm0.add(angA0);
        hkVector4f effm1 = angB1;
        effm1.add(angA1);

        hkVector4f sm;
        sm.setAdd(invInertiaA, invInertiaB);
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 e0;
        e0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 e1;
        e1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(e0);
        ja1->setEffMass(e1);
    }
}
}   // namespace f4m_1416c5fa0
