// src/f4staging/f4blk_141780000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141782000
namespace f4m_141782000 {
// src: PC_PDB_2019 0x141782000

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern int DAT_145b02960;

class ManifoldData {
public:
    char m_pad[80];
};

class LocalBuffer;

class hkLifoAllocator {
public:
    char m_pad[0x10];
    int m_maxSize;
    char* m_current;
    char* m_end;

protected:
    void* allocateFromNewSlab(int nbytes);

    friend void* FUN_141782000(LocalBuffer* self, int capacity, char const* what);
};

class LocalBuffer {
public:
    ManifoldData* m_data;
    int m_size;
};

void* FUN_141782000(LocalBuffer* self, int capacity, char const* what) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = capacity * static_cast<int>(sizeof(ManifoldData));
    int aligned = (bytes + 0x7f) & ~0x7f;
    char* pointer = allocator->m_current;
    char* newPointer = pointer + aligned;
    ManifoldData* data;
    if (aligned > allocator->m_maxSize || newPointer > allocator->m_end) {
        data = static_cast<ManifoldData*>(allocator->allocateFromNewSlab(aligned));
    } else {
        allocator->m_current = newPointer;
        data = reinterpret_cast<ManifoldData*>(pointer);
    }
    self->m_data = data;
    self->m_size = capacity;
    return self;
}
}   // namespace f4m_141782000

// @f4 0x141782090
namespace f4m_141782090 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

namespace hknpWeldingUtil
{
    class ManifoldData
    {
        char data[80];
    };
}

// src: PC_PDB_2019 0x141782090
template <>
hkLocalBuffer<hknpWeldingUtil::ManifoldData>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hknpWeldingUtil::ManifoldData)) + 127) & ~127;
    hknpWeldingUtil::ManifoldData* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator->blockFree(p, numBytes);
}
}   // namespace f4m_141782090

// @f4 0x141782da0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141782da0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getMaximumLinearTim@hknpConvexCompositeCollisionDetector@@SAGPEBUhknpSolverInfo@@PEBUhknpCdBody@@1@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/NarrowPhase/Detector/ConvexComposite/hknpConvexCompositeCollisionDetector.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hkAabb16;
class hkRefCountedProperties;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCdBody;
struct hknpCdBodyBase;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
struct hknpCollisionFlags;
class hknpCompositeCollisionDetector;
class hknpConvexCompositeCollisionDetector;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMotion;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpShape;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSurfaceVelocity;
class hknpCollisionDetector
{
public:
	virtual ~hknpCollisionDetector();
	unsigned int m_useChildCaches;
};
class hknpCompositeCollisionDetector : public hknpCollisionDetector
{
public:
};
class hknpConvexCompositeCollisionDetector : public hknpCompositeCollisionDetector
{
public:
	static unsigned short getMaximumLinearTim(hknpSolverInfo const * solverInfo, hknpCdBody const * cdBodyA, hknpCdBody const * cdBodyB);
};
struct hknpSolverInfo
{
	float m_tau;
	float m_frictionTau;
	hkSimdFloat32 m_damping;
	hkSimdFloat32 m_deltaTime;
	hkSimdFloat32 m_invDeltaTime;
	hkSimdFloat32 m_subStepDeltaTime;
	hkSimdFloat32 m_subStepInvDeltaTime;
	hkSimdFloat32 m_distanceToLinearTim;
	hkSimdFloat32 m_linearTimToDistance;
	hkSimdFloat32 m_collisionTolerance;
	hkSimdFloat32 m_unitScale;
	hkSimdFloat32 m_collisionAccuracy;
	float m_maxApproachSpeedForHighQualitySolver;
	int m_numSteps;
	float m_invNumSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_nominalGravityLength;
	float m_expectedDeltaTime;
	unsigned int m_stepSolveCount;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
};
struct hknpCdBodyBase
{
	const hknpBody* m_body;
	const hknpBodyQuality* m_quality;
	const hknpMotion* m_motion;
	const hknpShape* m_rootShape;
	const hknpMaterial* m_material;
	unsigned int m_shapeKey;
};
struct hknpCdBody : public hknpCdBodyBase
{
	const hknpShape* m_leafShape;
	const hkTransformf* m_transform;
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
class hknpBodyQuality
{
public:
	enum FlagsEnum {};
	int m_priority;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_supportedFlags;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_requestedFlags;
	float m_contactCachingRelativeMovementThreshold;
};
extern const __m128 DAT_142dba620;
unsigned short hknpConvexCompositeCollisionDetector::getMaximumLinearTim(const hknpSolverInfo* solverInfo, const hknpCdBody* cdBodyA, const hknpCdBody* cdBodyB)
{
    const hknpBody* bodyA = cdBodyA->m_body;
    const hknpBody* bodyB = cdBodyB->m_body;
    hkSimdFloat32 radA; radA.load<1>(&bodyA->m_radiusOfComCenteredBoundingSphere);
    hkSimdFloat32 radB; radB.load<1>(&bodyB->m_radiusOfComCenteredBoundingSphere);
    hkSimdFloat32 maxA = radA * hkSimdFloat32::fromFloat(cdBodyA->m_quality->m_contactCachingRelativeMovementThreshold);
    hkSimdFloat32 maxB = radB * hkSimdFloat32::fromFloat(cdBodyB->m_quality->m_contactCachingRelativeMovementThreshold);
    hkSimdFloat32 distA = hkSimdFloat32::fromUint16(bodyA->m_maxContactDistance);
    hkSimdFloat32 distB = hkSimdFloat32::fromUint16(bodyB->m_maxContactDistance);
    hkSimdFloat32 dist = (distB + distA) * solverInfo->m_linearTimToDistance;
    if (!bodyA->m_flags.anyIsSet(1))
        dist.setMin(dist, maxA);
    if (!bodyB->m_flags.anyIsSet(1))
        dist.setMin(dist, maxB);
    hkSimdFloat32 tim = solverInfo->m_distanceToLinearTim * dist;
    hkSimdFloat32 zero; zero.setZero(); tim.setMax(tim, zero);
    tim.setMin(tim, hkSimdFloat32::convert(DAT_142dba620));
    return (unsigned short)_mm_cvtsi128_si32(_mm_cvttps_epi32(tim.m_real));
}
}   // namespace f4m_141782da0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
