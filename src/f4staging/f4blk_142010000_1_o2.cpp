// src/f4staging/f4blk_142010000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <math.h>

// @f4 0x142011020
namespace f4m_142011020 {
// void hclVolumeConstraint::_calculateFramePosition(hkTransformf& instanceTransform, hkVector4f const* positionsIn) const
// src: PC_PDB_2019 0x142011020
struct hkVector4f_142011020
{
    __m128 m_quad;
};

struct FrameData_142011020
{
    hkVector4f_142011020 m_frameVector;
    unsigned short m_particleIndex;
    float m_weight;
    char pad[8];
};

struct hkTransformf_142011020
{
    hkVector4f_142011020 m_rotation[3];
    hkVector4f_142011020 m_translation;
};

struct hclVolumeConstraint_142011020
{
    char pad[0x20];
    FrameData_142011020* m_frameDatas;
    int m_frameDatasSize;
    int m_frameDatasCapacity;
    void FUN_142011020(hkTransformf_142011020& instanceTransform, const hkVector4f_142011020* positionsIn) const;
};

void hclVolumeConstraint_142011020::FUN_142011020(hkTransformf_142011020& instanceTransform, const hkVector4f_142011020* positionsIn) const
{
    const int numFrames = m_frameDatasSize;
    const FrameData_142011020* fd = m_frameDatas;
    __m128 pos = _mm_setzero_ps();
    for (int i = 0; i < numFrames; i++, fd++)
    {
        pos = _mm_add_ps(pos, _mm_mul_ps(_mm_set1_ps(fd->m_weight), positionsIn[fd->m_particleIndex].m_quad));
    }
    instanceTransform.m_translation.m_quad = pos;
}
}   // namespace f4m_142011020

// @f4 0x142011350
namespace f4m_142011350 {
// void hclVolumeConstraintMx::_calculateSinglesFramePosition(hkTransformf& instanceTransform, hkVector4f const* positionsIn) const
// src: PC_PDB_2019 0x142011350
struct hkVector4f_142011350
{
    __m128 m_quad;
};

// hclVolumeConstraintMx::FrameSingleData
struct FrameData_142011350
{
    hkVector4f_142011350 m_frameVector;
    unsigned short m_particleIndex;
    float m_weight;
    char pad[8];
};

struct hkTransformf_142011350
{
    hkVector4f_142011350 m_rotation[3];
    hkVector4f_142011350 m_translation;
};

struct hclVolumeConstraint_142011350
{
    char pad[0x30];
    FrameData_142011350* m_frameDatas;
    int m_frameDatasSize;
    int m_frameDatasCapacity;
    void FUN_142011350(hkTransformf_142011350& instanceTransform, const hkVector4f_142011350* positionsIn) const;
};

void hclVolumeConstraint_142011350::FUN_142011350(hkTransformf_142011350& instanceTransform, const hkVector4f_142011350* positionsIn) const
{
    const int numFrames = m_frameDatasSize;
    const FrameData_142011350* fd = m_frameDatas;
    __m128 pos = _mm_setzero_ps();
    for (int i = 0; i < numFrames; i++, fd++)
    {
        pos = _mm_add_ps(pos, _mm_mul_ps(_mm_set1_ps(fd->m_weight), positionsIn[fd->m_particleIndex].m_quad));
    }
    instanceTransform.m_translation.m_quad = _mm_add_ps(instanceTransform.m_translation.m_quad, pos);
}
}   // namespace f4m_142011350

// @f4 0x142011510
namespace f4m_142011510 {
class hclConstraintSet {
public:
    void* m_vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t m_pad0C;
    const char* m_name;
    uint64_t m_constraintId;
};

class hclVolumeConstraintMx : public hclConstraintSet {
public:
    struct ApplySingleData {
        hkVector4f m_localPos;
        uint16_t m_particleIndex;
        float m_stiffness;
    };

    hkArray<int, hkContainerHeapAllocator> m_frameBatchDatas;
    hkArray<int, hkContainerHeapAllocator> m_frameSingleDatas;
    hkArray<int, hkContainerHeapAllocator> m_applyBatchDatas;
    hkArray<ApplySingleData, hkContainerHeapAllocator> m_applySingleDatas;

protected:
    void _applySinglesForces(hkTransformf const& instanceTransform, hkVector4f* positionsInOut, hkSimdFloat32 const& constraintStiffness) const;
};

// src: PC_PDB_2019 0x142011510
void hclVolumeConstraintMx::_applySinglesForces(hkTransformf const& instanceTransform, hkVector4f* positionsInOut, hkSimdFloat32 const& constraintStiffness) const {
    const int numSingles = m_applySingleDatas.getSize();
    const ApplySingleData* singleData = m_applySingleDatas.begin();
    hkVector4f targetPos;
    for (int i = 0; i < numSingles; ++i, ++singleData) {
        targetPos.setTransformedPos(instanceTransform, singleData->m_localPos);
        const uint16_t particleIndex = singleData->m_particleIndex;
        hkSimdFloat32 stiffness(constraintStiffness.getReal() * singleData->m_stiffness);
        hkVector4f delta;
        delta.setSub(targetPos, positionsInOut[particleIndex]);
        positionsInOut[particleIndex].addMul(stiffness, delta);
    }
}
}   // namespace f4m_142011510

// @f4 0x142011690
namespace f4m_142011690 {
// src: reasoned (layout from the field offsets this function uses)
struct hkVehicleFrictionDescription : public hkReferencedObject
{
	struct Cinfo
	{
		hkVector4 m_wheelPosition[2];
		hkVector4 m_chassisCenterOfMass;
		hkVector4 m_directionRight;
		hkVector4 m_directionFront;
		hkVector4 m_directionUp;
		hkMatrix3 m_chassisFrictionInertiaInv;
		hkReal m_chassisMassInv;
		hkReal m_wheelAxleAngularInertia[2];
		hkReal m_wheelRadius[2];
		hkReal m_frictionEqualizer;
	};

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

	hkReal m_wheelDistance;
	hkReal m_chassisMassInv;
	AxisDescription m_axleDescr[2];
};

// src: PC_PDB_2019 0x142011690
void hkVehicleFrictionDescriptionInitValues(const hkVehicleFrictionDescription::Cinfo& ci, hkVehicleFrictionDescription& out)
{
	out.m_chassisMassInv = ci.m_chassisMassInv;
	out.m_axleDescr[0].m_wheelRadius = ci.m_wheelRadius[0];
	out.m_axleDescr[1].m_wheelRadius = ci.m_wheelRadius[1];
	out.m_axleDescr[0].m_wheelRadiusInv = 1.0f / ci.m_wheelRadius[0];
	out.m_axleDescr[1].m_wheelRadiusInv = 1.0f / ci.m_wheelRadius[1];
	out.m_axleDescr[0].m_wheelSurfaceInertia = ci.m_wheelAxleAngularInertia[0] * out.m_axleDescr[0].m_wheelRadiusInv;
	out.m_axleDescr[1].m_wheelSurfaceInertia = ci.m_wheelAxleAngularInertia[1] * out.m_axleDescr[1].m_wheelRadiusInv;
	out.m_axleDescr[0].m_wheelSurfaceInertiaInv = 1.0f / out.m_axleDescr[0].m_wheelSurfaceInertia;
	out.m_axleDescr[1].m_wheelSurfaceInertiaInv = 1.0f / out.m_axleDescr[1].m_wheelSurfaceInertia;

	hkReal pos0 = ci.m_directionFront.dot<3>(ci.m_wheelPosition[0]).getReal();
	hkReal pos1 = ci.m_wheelPosition[1].dot<3>(ci.m_directionFront).getReal();
	out.m_wheelDistance = hkMath::fabs(pos0 - pos1);

	hkReal distInv = 1.0f / out.m_wheelDistance;
	hkReal weight0 = hkMath::fabs(-(distInv * pos1));
	hkReal weight1 = hkMath::fabs(distInv * pos0);
	out.m_axleDescr[0].m_wheelDownForceFactor = 1.0f - ci.m_frictionEqualizer;
	out.m_axleDescr[0].m_wheelDownForceSumFactor = weight0 * ci.m_frictionEqualizer;
	out.m_axleDescr[1].m_wheelDownForceFactor = 1.0f - ci.m_frictionEqualizer;
	out.m_axleDescr[1].m_wheelDownForceSumFactor = weight1 * ci.m_frictionEqualizer;

	hkReal virtInvMass[2];
	for (int i = 0; i < 2; i++)
	{
		hkVector4 arm;
		arm.setSub(ci.m_wheelPosition[i], ci.m_chassisCenterOfMass);
		hkSimdReal radius;
		radius.setFromFloat(-ci.m_wheelRadius[i]);
		arm.setAddMul(arm, ci.m_directionUp, radius);
		hkVector4 lever;
		lever.setCross(arm, ci.m_directionRight);
		hkVector4 rotated;
		ci.m_chassisFrictionInertiaInv.multiplyVector(lever, rotated);
		virtInvMass[i] = rotated.dot<3>(lever).getReal() + out.m_chassisMassInv;
	}

	for (int i = 0; i < 2; i++)
	{
		hkReal ratio = virtInvMass[i] * out.m_axleDescr[i].m_wheelSurfaceInertia;
		out.m_axleDescr[i].m_wheelChassisMassRatio = ratio;
		hkReal x = ratio * (1.0f / 16.0f);
		out.m_axleDescr[i].m_xStart = x;
		hkReal step = powf(1.0f / x, 1.0f / 15.0f);
		out.m_axleDescr[i].m_xStep = step;
		int j;
		for (j = 0; j < 15; j++)
		{
			out.m_axleDescr[i].m_frictionCircleYtab[j] = 1.0f - powf(1.0f - x, 1.0f / ratio);
			x *= step;
		}
		out.m_axleDescr[i].m_frictionCircleYtab[j] = 1.0f;
	}
}
}   // namespace f4m_142011690
