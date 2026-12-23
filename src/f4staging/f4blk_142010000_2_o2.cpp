// src/f4staging/f4blk_142010000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142012b40
#pragma push_macro("HK_REAL_HIGH")
namespace f4m_142012b40 {
#define HK_REAL_HIGH    1.8446726e+019f

extern "C" const float DAT_142c48d60;   // 1.0f
extern "C" const float DAT_142c4b18c;   // FLT_EPSILON

// src: PDB 1.10.155
struct hkp1Lin2AngJacobian
{
	hkVector4f m_linear0;
	hkVector4f m_angular[2];
};

// src: PDB 1.10.155
struct hkpVehicleFrictionAxisTmp
{
	hkp1Lin2AngJacobian m_forwardJac;
	hkp1Lin2AngJacobian m_sideJac;
	hkReal m_forward_vel;
	hkReal m_forwardSlipVel;
	hkReal m_sideSlipVel;
	hkReal m_wheel_down_force;
	hkReal m_sideVirtMass;
	hkReal m_invSideVirtMass;
	hkReal m_wheelForwardVirtMass;
	hkReal m_invWheelForwardVirtMass;
	hkReal m_forwardImpulse;
	hkReal m_sideImpulse;
	hkReal m_maxForwardImpulse;
	hkReal m_maxSideImpulse;
	hkReal m_invMaxForwardImpulse;
	hkReal m_invMaxSideImpulse;
	hkReal m_restForwardSlipImpulse;
};

// src: PDB 1.10.155
struct hkpVehicleFrictionStatus
{
	struct AxisStatus
	{
		hkReal m_forward_slip_velocity;
		hkReal m_side_slip_velocity;
		hkReal m_skid_energy_density;
		hkReal m_side_force;
		hkReal m_delayed_forward_impulse;
		hkReal m_sideRhs;
		hkReal m_forwardRhs;
		hkReal m_relativeSideForce;
		hkReal m_relativeForwardForce;
	};
};

// src: PDB 1.10.155
struct hkpVehicleFrictionDescription
{
	struct AxisDescription
	{
		hkReal m_frictionCircleYtab[16];
		hkReal m_xStep;
		hkReal m_xStart;
		hkReal m_wheelSurfaceInertia;
		hkReal m_wheelSurfaceInertiaInv;
		hkReal m_wheelChassisMassRatio;
		hkReal m_wheelRadius;
		hkReal m_wheelRadiusInv;
		hkReal m_wheelDownForceFactor;
		hkReal m_wheelDownForceSumFactor;
	};
};

struct hkpVehicleFrictionSolverAxleParams;

// src: PDB 1.10.155
static void FUN_142012970( const hkpVehicleFrictionDescription::AxisDescription* adesc,
										  hkReal sideForce,
										  hkReal forwardForce,
										  hkReal& scaleXOut,
										  hkReal& scaleYOut )
{
	hkReal sideScaled = sideForce * adesc->m_xStart;
	hkReal forwardScaled = forwardForce * adesc->m_frictionCircleYtab[0];
	hkReal sum = forwardScaled * forwardScaled + sideScaled * sideScaled;
	for ( int i = 0; i < 16; ++i )
	{
		hkReal t = forwardForce * adesc->m_frictionCircleYtab[i];
		hkReal u = sideScaled * adesc->m_xStep;
		forwardScaled = t;
		sideScaled = u;
		sum = t * t + u * u;
		if ( sum > 1.0f )
			break;
	}
	hkReal root = hkMath::sqrt( sum );
	hkReal other = hkMath::sqrt( forwardScaled * forwardScaled ) - 1.0f;
	scaleXOut = hkMath::clamp( root - other, -1.1f, 1.1f );
	scaleYOut = hkMath::clamp( other + root, -1.1f, 1.1f );
}

// src: PC_PDB_2019 0x142012b40
void hkVehicleFrictionSolverClipImpulse( const hkpVehicleFrictionSolverAxleParams* apar,
										 hkpVehicleFrictionAxisTmp* atmp,
										 const hkpVehicleFrictionDescription::AxisDescription* adesc,
										 hkpVehicleFrictionStatus::AxisStatus* astatus )
{
	const hkReal relativeSideForce = hkMath::clamp( atmp->m_invMaxSideImpulse * atmp->m_sideImpulse,
													-HK_REAL_HIGH, HK_REAL_HIGH );
	const hkReal relativeForwardForce = hkMath::clamp( atmp->m_invMaxForwardImpulse * atmp->m_forwardImpulse,
													   -HK_REAL_HIGH, HK_REAL_HIGH );

	astatus->m_relativeSideForce = relativeSideForce;
	astatus->m_relativeForwardForce = relativeForwardForce;

	if ( !(relativeForwardForce * relativeForwardForce + relativeSideForce * relativeSideForce >= 1.0f) )
	{
		atmp->m_restForwardSlipImpulse = 0.0f;
		return;
	}

	hkReal scaleX;
	hkReal scaleY;

	FUN_142012970( adesc, relativeSideForce, relativeForwardForce, scaleX, scaleY );
	const hkReal epsilon = 1.1920929e-07f;

	hkReal sideResidual = atmp->m_sideImpulse;
	const hkReal newSideImpulse = atmp->m_maxSideImpulse * scaleX;
	const hkReal newForwardImpulse = atmp->m_maxForwardImpulse * scaleY;
	atmp->m_sideImpulse = newSideImpulse;
	sideResidual -= newSideImpulse;
	atmp->m_restForwardSlipImpulse = atmp->m_forwardImpulse - newForwardImpulse;
	atmp->m_forwardImpulse = newForwardImpulse;

	scaleX = atmp->m_forward_vel * atmp->m_forward_vel + atmp->m_sideSlipVel * atmp->m_sideSlipVel;
	if ( hkMath::equal( scaleX, 0.0f, epsilon ) )
		scaleX = epsilon;

	const hkReal forwardEnergy = atmp->m_invWheelForwardVirtMass * atmp->m_restForwardSlipImpulse * atmp->m_maxForwardImpulse;
	const hkReal sideEnergy = sideResidual * atmp->m_invSideVirtMass * atmp->m_maxSideImpulse;

	scaleX = ( sideEnergy * sideEnergy + forwardEnergy * forwardEnergy ) * ( 1.0f / scaleX );
	astatus->m_skid_energy_density = hkMath::sqrt( scaleX );
}
}   // namespace f4m_142012b40
#pragma pop_macro("HK_REAL_HIGH")
