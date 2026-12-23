// src/f4staging/f4blk_1417b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417b0100
namespace f4m_1417b0100 {
// src: PC_PDB_2019 0x1417b0100
// hknpMxContactSolver::allocateTemps'::`2'::Impl::allocateTemps(jacobianRange, writer)


struct Base_1417b0100
{
	unsigned char m_auPad00[0x08];
	int           m_i8;           // +0x08
};

struct Writer_1417b0100
{
	Base_1417b0100* m_pBase0;     // +0x00
	void*           m_pData8;     // +0x08
	int             m_i10;        // +0x10
	int             m_i14;        // +0x14
};

struct Range_1417b0100
{
	void*          m_pData0;      // +0x00
	unsigned short m_u8;          // +0x08
	unsigned short m_uA;          // +0x0a
	int            m_iC;          // +0x0c
};

struct C_1417b0100
{
	unsigned char   m_auPad000[0x0c];
	int             m_iC;         // +0x0c
	unsigned char   m_auPad010[0x20];
	Range_1417b0100 m_range30;    // +0x30
};

extern "C" void FUN_14175e690(Writer_1417b0100* apWriter, int aiValue, int aiCount);
extern "C" void FUN_14175eab0(Range_1417b0100* apRange, const Writer_1417b0100* apWriter);

// The range head keeps only the low words of the writer's two 32-bit counters.
void FUN_1417b0100(C_1417b0100* apThis, Writer_1417b0100* apWriter)
{
	void* pData = apWriter->m_pData8;
	unsigned short uWord10 = (unsigned short)apWriter->m_i10;
	unsigned short uWord14 = (unsigned short)apWriter->m_i14;
	int iCount = -(apWriter->m_pBase0->m_i8 + apWriter->m_i14);

	Range_1417b0100& kRange = apThis->m_range30;
	kRange.m_pData0 = pData;
	kRange.m_u8 = uWord10;
	kRange.m_uA = uWord14;
	kRange.m_iC = iCount;

	FUN_14175e690(apWriter, apThis->m_iC, 16);

	FUN_14175eab0(&apThis->m_range30, apWriter);
}
}   // namespace f4m_1417b0100

// @f4 0x1417b02f0
namespace f4m_1417b02f0 {
// src: PC_PDB_2019 0x1417b02f0

// Q14: hknpContactSolverSetup_setRhsSubLastVelocity<4,1>; that name belongs to its twin 0x14191f8f0 (one name, one address).
void FUN_1417b02f0(
    const hkVector4f& linear0,
    const hkMxVectorf<4>& angular0,
    const hkMxVectorf<4>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkMxSinglef<4> aLast;
    aLast.setVector(mALastAngularVelocity);

    hkMxSinglef<4> bLast;
    bLast.setVector(mBLastAngularVelocity);

    hkMxVectorf<4> b;
    b.setMul(angular1, bLast);

    hkMxVectorf<4> c;
    c.setAddMul(b, angular0, aLast);

    hkVector4f vel;
    vel.setSub(mALastLinearVelocity, mBLastLinearVelocity);

    hkMxSinglef<4> v;
    v.setVector(vel);

    hkMxSinglef<4> l0;
    l0.setVector(linear0);

    c.addMul(v, l0);

    hkVector4f sc;
    c.horizontalAdd<3>(sc);
    updatedRhs.setAdd(sc, rhs);
}
}   // namespace f4m_1417b02f0

// @f4 0x1417b0da0
namespace f4m_1417b0da0 {
struct hknpSolverStep
{
    hkSimdFloat32 m_rhsFactor;          // 0x00
    hkSimdFloat32 m_frictionRhsFactor;  // 0x10
    uint32_t m_flags;                   // 0x20
};

struct hknpContactSolverTemp;
template <int NumContactPoints> struct hknpMxContactJacobianBase;

struct hknpContactFrictionJacobian
{
    hkFloat32 m_frictionEffMass[3];                     // 0x00
    hkFloat32 m_frictionRadius[1];                      // 0x0c
    hkFloat32 m_frictionRhs[3];                         // 0x10
    hkFloat32 m_maxFrictionImpulse[1];                  // 0x1c
    hkHalf m_deltaFrictionRhs[3];                       // 0x20
    hkHalf m_padding;                                   // 0x26
    __declspec(align(16)) hkHalf m_friction01Lin0[8];   // 0x30
    hkHalf m_friction0Ang01[8];                         // 0x40
    hkHalf m_friction1Ang01[8];                         // 0x50
    hkHalf m_frictionAngularAng01[8];                   // 0x60
};

template <int NumBodiesA, int NumBodiesB>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<1>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVectorf<1> m_linear0;                   // 0x20
    hkMxVectorf<1> m_linearVelocityA;           // 0x30
    hkMxVectorf<1> m_angularVelocityA;          // 0x40
    hkMxVectorf<1> m_invInertiaA;               // 0x50
    hkMxVectorf<1> m_linearVelocityB;           // 0x60
    hkMxVectorf<1> m_angularVelocityB;          // 0x70
    hkMxVectorf<1> m_invInertiaB;               // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xa0
};

namespace hknpContactSolverFunctions
{
    template <int Flags, typename Velocities>
    void calcFrictionImpulse3(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const Velocities& cp,
        hkVector4f& dvOut);

    // src: PC_PDB_2019 0x1417b0da0
    template <>
    void calcFrictionImpulse3<0, VelocitiesForContactPoints<1, 1> >(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const VelocitiesForContactPoints<1, 1>& cp,
        hkVector4f& dvOut)
    {
        hkVector4f friction0Ang0, friction0Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

        hkVector4f friction1Ang0, friction1Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);

        hkVector4f vel2v, friction2Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &vel2v, &friction2Ang1);

        hkVector4f angularVelocityA = cp.m_angularVelocityA.getVector<0>();

        hkVector4f vel0v;
        vel0v.setMul(angularVelocityA, friction0Ang0);

        hkVector4f vel1v;
        vel1v.setMul(angularVelocityA, friction1Ang0);

        vel2v.setMul(vel2v, angularVelocityA);

        // Q14: unpack linear friction rows before body-B multiplies so MSVC keeps the 5-XMM frame and prologue schedule
        hkVector4f friction0Lin, friction1Lin;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &friction0Lin, &friction1Lin);

        // Q14: explicit setMul + add temporaries prevent MSVC from hoisting lin0 ahead of body-B friction0 and swapping vel1v's final addps
        hkVector4f angularVelocityB = cp.m_angularVelocityB.getVector<0>();
        hkVector4f b0;
        b0.setMul(angularVelocityB, friction0Ang1);
        vel0v.add(b0);

        hkVector4f b1;
        b1.setMul(angularVelocityB, friction1Ang1);
        vel1v.add(b1);

        hkVector4f b2;
        b2.setMul(angularVelocityB, friction2Ang1);
        vel2v.add(b2);

        hkVector4f c;
        c.setSub(cp.m_linearVelocityA.getVector<0>(), cp.m_linearVelocityB.getVector<0>());

        hkVector4f l0;
        l0.setMul(friction0Lin, c);
        vel0v.add(l0);

        hkVector4f l1;
        l1.setMul(friction1Lin, c);
        vel1v.add(l1);

        // HK_TRANSPOSE3f(vel0v, vel1v, vel2v)
        {
            const hkQuadFloat32 _tmp = _mm_unpacklo_ps(vel0v.m_quad, vel1v.m_quad);
            const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(vel0v.m_quad, vel1v.m_quad), vel2v.m_quad, 0xe4);
            vel0v.m_quad = _mm_movelh_ps(_tmp, vel2v.m_quad);
            vel1v.m_quad = _mm_shuffle_ps(_mm_movehl_ps(vel0v.m_quad, _tmp), vel2v.m_quad, 0xd4);
            vel2v.m_quad = _ctmp;
        }

        vel0v.add(vel1v);
        hkVector4f vel;
        vel.setAdd(vel2v, vel0v);

        hkVector4f frictionRhs;
        frictionRhs.load<4>(jac->m_frictionRhs);

        hkVector4f deltaFrictionRhs;
        deltaFrictionRhs.load<4>(jac->m_deltaFrictionRhs);

        frictionRhs.addMul(deltaFrictionRhs, solverStep.m_frictionRhsFactor);
        dvOut.setSub(frictionRhs, vel);
    }
}
}   // namespace f4m_1417b0da0

// @f4 0x1417b0ed0
namespace f4m_1417b0ed0 {
// src: PDB 1.10.155 (member, the size, 0x10)
struct hknpContactSolverTemp
{
	float m_impulseApplied[4][1];
};

// src: PDB 1.10.155 (members, the size, 0x30)
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;
};

// src: PDB 1.10.155 (members, the size, 0x70)
struct hknpContactFrictionJacobian
{
	float m_frictionEffMass[3];
	float m_frictionRadius[1];
	float m_frictionRhs[3];
	float m_maxFrictionImpulse[1];
	hkHalf m_deltaFictionRhs[3];
	hkHalf m_padding;
	__declspec(align(16)) hkHalf m_friction01Lin0[8];
	hkHalf m_friction0Ang01[8];
	hkHalf m_friction1Ang01[8];
	hkHalf m_frictionAngularAng01[8];
};

template <int PointCount>
struct hknpMxContactJacobianBase;

// src: PDB 1.10.155 (members, the size of the 1, 1 instance, 0xb0)
template <int FirstPointCount, int SecondPointCount>
struct VelocitiesForContactPoints
{
	const hknpMxContactJacobianBase<1>* m_jac;
	int m_jacobianId;
	hknpContactSolverTemp* m_temps;
	hkMxVectorf<1> m_linear0;
	hkMxVectorf<1> m_linearVelocityA;
	hkMxVectorf<1> m_angularVelocityA;
	hkMxVectorf<1> m_invInertiaA;
	hkMxVectorf<1> m_linearVelocityB;
	hkMxVectorf<1> m_angularVelocityB;
	hkMxVectorf<1> m_invInertiaB;
	hkSimdFloat32 m_sumImpulses;
	hkSimdFloat32 m_sumImpulsesUnclipped;
};

// src: PDB 1.10.155 (the friction-impulse function template)
struct hknpContactSolverFunctions
{
	template <int FrictionIndex, class Velocities>
	static void applyFrictionImpulse3(const hknpContactFrictionJacobian* jac, const hknpSolverStep& solverStep, Velocities& cp, const hkVector4f& impulse, hknpContactSolverTemp* temps);
};

// src: PDB 1.10.155 0x1417b0ed0
template <>
void hknpContactSolverFunctions::applyFrictionImpulse3<0, VelocitiesForContactPoints<1, 1> >(const hknpContactFrictionJacobian* jac, const hknpSolverStep& solverStep, VelocitiesForContactPoints<1, 1>& cp, const hkVector4f& impulse, hknpContactSolverTemp* temps)
{
	hkVector4f lin0Lin0;
	hkVector4f lin1Lin0;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0Lin0, &lin1Lin0);

	hkVector4f friction0Ang0;
	hkVector4f friction0Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

	hkVector4f invInertiaA;
	invInertiaA = cp.m_invInertiaA.getVector<0>();
	hkVector4f invInertiaB;
	invInertiaB = cp.m_invInertiaB.getVector<0>();
	hkVector4f linearVelocityB;
	linearVelocityB = cp.m_linearVelocityB.getVector<0>();
	hkVector4f angularVelocityA;
	angularVelocityA = cp.m_angularVelocityA.getVector<0>();
	hkVector4f linearVelocityA;
	linearVelocityA = cp.m_linearVelocityA.getVector<0>();
	hkVector4f angularVelocityB;
	angularVelocityB = cp.m_angularVelocityB.getVector<0>();

	hkSimdFloat32 imp0;
	imp0 = impulse.getComponent<0>();

	friction0Ang0.mul(invInertiaA);

	hkVector4f lin0;
	lin0.setBroadcast<3>(invInertiaA);
	lin0.mul(lin0Lin0);
	lin0.mul(imp0);
	linearVelocityA.add(lin0);

	friction0Ang0.mul(imp0);
	angularVelocityA.add(friction0Ang0);

	friction0Ang1.mul(invInertiaB);

	hkVector4f lin1;
	lin1.setBroadcast<3>(invInertiaB);
	lin1.mul(lin0Lin0);
	lin1.mul(imp0);
	linearVelocityB.sub(lin1);

	friction0Ang1.mul(imp0);
	angularVelocityB.add(friction0Ang1);

	hkVector4f friction1Ang0;
	hkVector4f friction1Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);

	hkSimdFloat32 imp1;
	imp1 = impulse.getComponent<1>();

	friction1Ang0.mul(invInertiaA);

	lin0.setBroadcast<3>(invInertiaA);
	lin0.mul(lin1Lin0);
	lin0.mul(imp1);
	linearVelocityA.add(lin0);

	friction1Ang0.mul(imp1);
	angularVelocityA.add(friction1Ang0);

	friction1Ang1.mul(invInertiaB);

	lin1.setBroadcast<3>(invInertiaB);
	lin1.mul(lin1Lin0);
	lin1.mul(imp1);
	linearVelocityB.sub(lin1);

	friction1Ang1.mul(imp1);
	angularVelocityB.add(friction1Ang1);

	hkVector4f friction2Ang0;
	hkVector4f friction2Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &friction2Ang0, &friction2Ang1);

	hkSimdFloat32 frictionRadius;
	frictionRadius.load<1>(jac->m_frictionRadius);

	hkSimdFloat32 imp2;
	imp2 = impulse.getComponent<2>();
	imp2.mul(frictionRadius);

	friction2Ang0.mul(invInertiaA);
	friction2Ang0.mul(imp2);
	angularVelocityA.add(friction2Ang0);

	friction2Ang1.mul(invInertiaB);
	friction2Ang1.mul(imp2);
	angularVelocityB.add(friction2Ang1);

	cp.m_linearVelocityA.setVector<0>(linearVelocityA);
	cp.m_angularVelocityA.setVector<0>(angularVelocityA);
	cp.m_linearVelocityB.setVector<0>(linearVelocityB);
	cp.m_angularVelocityB.setVector<0>(angularVelocityB);
}
}   // namespace f4m_1417b0ed0
