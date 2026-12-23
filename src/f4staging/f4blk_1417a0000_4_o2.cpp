// src/f4staging/f4blk_1417a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417a4220
namespace f4m_1417a4220 {
typedef uint64_t vfunc_t(...);

uint8_t * FUN_1417a4220(vfunc_t *a1,uint8_t *a2,uint8_t *a3, uint8_t *a4,uint8_t *a5,uint8_t *a6, uint8_t *a7,uint8_t *a8,uint8_t *a9)
{
    uint8_t v1;

    v1 = a5[0x20];
    do {
        if (a1 != (vfunc_t *)0x0) {
            (*(vfunc_t *)(a1))(a2,a3,a4,(uint8_t *)a5,a6,a7,a8, a9);
        }
        a5 = *(uint8_t **)(a5 + 0x10);
    } while ((a5 != (uint8_t *)0x0) && (a5[0x20] == v1));
    return a5;
}
}   // namespace f4m_1417a4220

// @f4 0x1417a4650
namespace f4m_1417a4650 {
struct hkpSolverInfo;
struct hknpAtomSolverStep;

class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getAngularDv0() const { return m_angular[1].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
};

namespace hkpJacobianSchemaInfo
{
	struct Angular1D {};
}

class hkpJacobian1dAngularSchema : public hkpJacobianSchemaInfo::Angular1D
{
public:
	hkp2AngJacobian m_jac;
};

struct hkpSolverElemTemp
{
	union
	{
		hkReal m_impulseApplied;
		hkReal m_usedImpulseFactor;
	};
};

namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
	};
}

namespace hknpAtomSolverFunctions
{
	template <typename ACCUM, typename INFO, typename STEP>
	void solve1dAngular(const INFO& info, const STEP& temp, const hkpJacobian1dAngularSchema& schema,
		ACCUM* __restrict mA, ACCUM* __restrict mB, hkpSolverElemTemp* __restrict temps);

	// src: PC_PDB_2019 0x1417a4650
	template <typename ACCUM, typename INFO, typename STEP>
	void solve1dAngular(const INFO& info, const STEP& temp, const hkpJacobian1dAngularSchema& schema,
		ACCUM* __restrict mA, ACCUM* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		const hkp2AngJacobian& jac = schema.m_jac;

		hkVector4f dv;
		dv.setMul(jac.m_angular[0], mA->m_angularVel);
		dv.addMul(jac.m_angular[1], mB->m_angularVel);

		hkSimdFloat32 impulse = (jac.getAngularDv0() - dv.horizontalAdd<3>()) * jac.getEffMassSr();

		hkVector4f impA; impA.setMul(mA->m_invMasses, impulse);
		hkVector4f impB; impB.setMul(mB->m_invMasses, impulse);
		mA->m_angularVel.addMul(impA, jac.m_angular[0]);
		mB->m_angularVel.addMul(impB, jac.m_angular[1]);

		hkSimdFloat32 applied; applied.load<1>(&temps->m_impulseApplied);
		applied.add(impulse);
		applied.store<1>(&temps->m_impulseApplied);
	}

	template void solve1dAngular<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo&, const hknpAtomSolverStep&,
		const hkpJacobian1dAngularSchema&, hknpVelocityAccumulator* __restrict, hknpVelocityAccumulator* __restrict, hkpSolverElemTemp* __restrict);
}
}   // namespace f4m_1417a4650

// @f4 0x1417a4ae0
namespace f4m_1417a4ae0 {
struct hkpSolverInfo;
struct hknpAtomSolverStep;

struct hkpSolverElemTemp
{
    float m_impulseApplied;
};

namespace
{
    // Field names inferred from the velocity updates.
    struct hknpVelocityAccumulator
    {
        hkVector4f linearVelocity;
        hkVector4f angularVelocity;
        hkVector4f invMasses;
    };
}

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    template <class Accumulator>
    hkSimdFloat32 getLinearDv0(const Accumulator* mA, const Accumulator* mB) const
    {
        hkVector4f linear, angular;
        linear.setSub(mA->linearVelocity, mB->linearVelocity);
        linear.mul(m_linear0);
        angular.setMul(m_angular[0], mA->angularVelocity);
        angular.addMul(m_angular[1], mB->angularVelocity);
        angular.add(linear);
        return m_linear0.getComponent<3>() - angular.horizontalAdd<3>();
    }

    hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
    hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }

    template <class Accumulator>
    void applyImpulse(hkSimdFloat32Parameter impulse, Accumulator* mA, Accumulator* mB) const
    {
        hkVector4f scaleA, scaleB;
        scaleA.setMul(mA->invMasses, impulse);
        scaleB.setMul(mB->invMasses, impulse);
        mA->linearVelocity.addMul(scaleA.getComponent<3>(), m_linear0);
        mB->linearVelocity.subMul(scaleB.getComponent<3>(), m_linear0);
        mB->angularVelocity.addMul(scaleB, m_angular[1]);
        mA->angularVelocity.addMul(scaleA, m_angular[0]);
    }
};

class hkpJacobian1dBilateralSchema
{
public:
    hkp1Lin2AngJacobian m_jac;
};

namespace hknpAtomSolverFunctions
{
    template <class Accumulator, class SolverInfo, class SolverStep>
    void solve1dBilateralWithImpulseLimit(const SolverInfo& info, const SolverStep& temp,
        const hkpJacobian1dBilateralSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB,
        hkpSolverElemTemp* __restrict temps);

    // src: PC_PDB_2019 0x1417a4ae0
    template <>
    void solve1dBilateralWithImpulseLimit<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo& info, const hknpAtomSolverStep& temp,
        const hkpJacobian1dBilateralSchema& schema, hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB,
        hkpSolverElemTemp* __restrict temps)
    {
        const hkSimdFloat32 vel = schema.m_jac.getLinearDv0(mA, mB);
        hkSimdFloat32 impulse = vel * schema.m_jac.getEffMassSr();
        hkSimdFloat32 applied;
        applied.load<1>(&temps->m_impulseApplied);
        const hkSimdFloat32 limit = schema.m_jac.getUserValueSr();
        const hkSimdFloat32 minImpulse = -limit - applied;
        const hkSimdFloat32 maxImpulse = limit - applied;
        impulse.setMax(minImpulse, impulse);
        impulse.setMin(maxImpulse, impulse);
        schema.m_jac.applyImpulse(impulse, mA, mB);
        applied.add(impulse);
        applied.store<1>(&temps->m_impulseApplied);
    }
}
}   // namespace f4m_1417a4ae0
