// src/f4staging/f4blk_141f90000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141f9c050
namespace f4m_141f9c050 {
extern void FUN_141f9c2f0(uint64_t, uint64_t, uint64_t);

void FUN_141f9c050(int64_t argument1,uint64_t argument2)
{
  int value1;
  uint8_t value2;

  value1 = *(int *)(argument1 + 0x20);
  value2 = 0;
  if (0 < value1) {
    do {
      FUN_141f9c2f0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value2));
      value2 = value2 + 1;
    } while ((int)(uint32_t)value2 < value1);
  }
  return;
}
}   // namespace f4m_141f9c050

// @f4 0x141f9c0c0
namespace f4m_141f9c0c0 {
// Empty stub: returns immediately without touching any state.
void FUN_141f9c0c0() {
}
}   // namespace f4m_141f9c0c0

// @f4 0x141f9c0d0
namespace f4m_141f9c0d0 {
// Empty stub: returns immediately without touching any state.
void FUN_141f9c0d0() {
}
}   // namespace f4m_141f9c0d0

// @f4 0x141f9c0e0
namespace f4m_141f9c0e0 {
// Empty stub: returns immediately without touching any state.
void FUN_141f9c0e0() {
}
}   // namespace f4m_141f9c0e0

// @f4 0x141f9c0f0
namespace f4m_141f9c0f0 {
void FUN_141f9c100();

void FUN_141f9c0f0(void)
{
    FUN_141f9c100();
    return;
}
}   // namespace f4m_141f9c0f0

// @f4 0x141f9c100
namespace f4m_141f9c100 {
// src: PC_PDB_2019 0x141f9c100

class hkTransformf;

class hkVector4f
{
public:
    template <int I>
    inline void zeroComponent()
    {
        if (I == 2)
        {
            m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, _mm_setzero_ps()), _MM_SHUFFLE(2, 3, 1, 0));
        }
    }

    __m128 m_quad;

    inline hkVector4f& operator=(const hkVector4f& a_rhs)
    {
        m_quad = a_rhs.m_quad;
        return *this;
    }

    void setTransformedPos(const hkTransformf& a_transform, const hkVector4f& a_pos);
    void setTransformedInversePos(const hkTransformf& a_transform, const hkVector4f& a_pos);
};

struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

struct hknpBodyId
{
    int m_serialAndIndex;
};

class hknpVehicleWheelCollide
{
public:
    struct CollisionDetectionWheelOutput
    {
        hkContactPoint m_contactPoint;
        hknpBodyId m_contactBodyId;
        float m_contactFriction;
        unsigned int m_contactShapeKey;
        float m_currentSuspensionLength;
        float m_suspensionClosingSpeed;
        float m_suspensionScalingFactor;
        char m_pad38[8];
    };
};

class hkRotationf
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

template <typename T, typename Allocator = void>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline T& operator[](int a_index) { return m_data[a_index]; }
    inline const T& operator[](int a_index) const { return m_data[a_index]; }
};

struct hkContainerHeapAllocator {};

class hknpVehicleInstance;

class hknpVehicleLinearCastWheelCollide
{
public:
    struct WheelState
    {
        char m_pad00[0x30];
        hkTransformf m_transform;
        char m_pad70[0x10];
    };

    char m_pad00[0x18];
    hkArray<WheelState, hkContainerHeapAllocator> m_wheelStates;

    void centerWheelContactPoint(
        const hknpVehicleInstance* vehicle,
        unsigned char wheelIndex,
        hknpVehicleWheelCollide::CollisionDetectionWheelOutput& cdInfo) const;
};

void hknpVehicleLinearCastWheelCollide::centerWheelContactPoint(
    const hknpVehicleInstance* vehicle,
    unsigned char wheelIndex,
    hknpVehicleWheelCollide::CollisionDetectionWheelOutput& cdInfo) const
{
    const WheelState& wheelState = m_wheelStates[wheelIndex];

    hkVector4f positionWheelSpace;
    positionWheelSpace.setTransformedInversePos(wheelState.m_transform, cdInfo.m_contactPoint.m_position);

    positionWheelSpace.zeroComponent<2>();

    hkVector4f newPosition;
    newPosition.setTransformedPos(wheelState.m_transform, positionWheelSpace);

    cdInfo.m_contactPoint.m_position = newPosition;
}
}   // namespace f4m_141f9c100

// @f4 0x141f9c170
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f9c170 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpWorld;

struct hknpCollisionResult {
    struct BodyInfo {
        hkUint32 m_bodyId;
        hkUint16 m_shapeTag;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    hknpCollisionResult() {
        m_position.setZero();
        m_normal.setZero();
        m_userData = 0;
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = 0x7fffffff;
        m_queryBodyInfo.m_shapeTag = 0xffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = 0x7fffffff;
        m_hitBodyInfo.m_shapeTag = 0xffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint64 m_userData;
};

class hknpVehicleData : public hkReferencedObject {
public:
    uint8_t pad10[0x10];
    hkUint8 m_numWheels;
};

class hknpVehicleInstance {
public:
    uint8_t pad00[0x28];
    hknpVehicleData* m_data;
};

class hknpVehicleWheelCollide : public hkReferencedObject {
public:
    struct CollisionDetectionWheelOutput {
        uint8_t data[64];
    };

    virtual void vfunc04() {}
    virtual void collideWheels(float deltaTime, const hknpVehicleInstance* vehicle,
                               CollisionDetectionWheelOutput* cdInfoOut, hknpWorld* world) = 0;
};

class hknpVehicleLinearCastWheelCollide : public hknpVehicleWheelCollide {
public:
    virtual void collideWheels(float deltaTime, const hknpVehicleInstance* vehicle,
                               CollisionDetectionWheelOutput* cdInfoOut, hknpWorld* world);
    virtual void vfunc06() {}
    virtual void vfunc07() {}
    virtual void vfunc08() {}
    virtual void vfunc09() {}
    virtual void updateWheelState(const hknpVehicleInstance* vehicle, hkUint8 wheelNum,
                                  CollisionDetectionWheelOutput& cdInfoOut) {}
    virtual hkBool castSingleWheel(const hknpVehicleInstance* vehicle, hkUint8 wheelNum,
                                   hknpWorld* world, hknpCollisionResult& linearCastOutput) {
        return false;
    }
    virtual void calcSingleWheelGroundContact(const hknpVehicleInstance* vehicle, hkUint8 wheelNum,
                                              const hknpCollisionResult& linearCastOutput,
                                              hknpWorld* world,
                                              CollisionDetectionWheelOutput& cdInfoOut) {}
    virtual void updateWheelNotTouchingGround(const hknpVehicleInstance* vehicle, hkUint8 wheelNum,
                                              CollisionDetectionWheelOutput& cdInfoOut) {}
};

// src: PC_PDB_2019 0x141f9c170
void hknpVehicleLinearCastWheelCollide::collideWheels(
    float deltaTime,
    const hknpVehicleInstance* vehicle,
    hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfoOut,
    hknpWorld* world) {
    (void)deltaTime;
    int numWheels = vehicle->m_data->m_numWheels;
    for (hkUint8 wheelNum = 0; wheelNum < numWheels; ++wheelNum) {
        CollisionDetectionWheelOutput& currentWheelInfo = cdInfoOut[wheelNum];
        hknpCollisionResult linearCastOutput;
        if (castSingleWheel(vehicle, wheelNum, world, linearCastOutput)) {
            calcSingleWheelGroundContact(vehicle, wheelNum, linearCastOutput, world, currentWheelInfo);
        } else {
            updateWheelNotTouchingGround(vehicle, wheelNum, currentWheelInfo);
        }
        updateWheelState(vehicle, wheelNum, currentWheelInfo);
    }
}
}   // namespace f4m_141f9c170
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f9c600
namespace f4m_141f9c600 {
extern const unsigned char DAT_142c4a818[];

class hknpVehicleInstance;
class hknpShape;
class hknpCollisionFilter;
class hknpBody;
class hknpCollisionQueryCollector;

// src: PC_PDB_2019 0x141f9c600
struct hknpBodyId
{
	int m_value;
};

// src: PC_PDB_2019 0x141f9c600
struct hknpMaterialId
{
	unsigned short m_value;
};

// src: PC_PDB_2019 0x141f9c600
struct hknpQueryFilterData
{
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	unsigned long long m_shapeUserData;
};

// src: PC_PDB_2019 0x141f9c600
struct hknpCollisionResultBodyInfo
{
	hknpBodyId m_bodyId;
	hknpMaterialId m_shapeMaterialId;
	unsigned int m_shapeKey;
	unsigned int m_shapeCollisionFilterInfo;
	unsigned long long m_shapeUserData;
};

// src: PC_PDB_2019 0x141f9c600
struct hknpCollisionResult
{
	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	hknpCollisionResultBodyInfo m_queryBodyInfo;
	hknpCollisionResultBodyInfo m_hitBodyInfo;
	int m_queryType;
	unsigned int m_hitResult;

	hknpCollisionResult()
	{
		m_queryType = 0;
		m_hitResult = 0;
		m_fraction = 3.40282e38f;
		m_position.setZero();
		m_normal.setZero();
		m_queryBodyInfo.m_bodyId.m_value = 0x7fffffff;
		m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId.m_value = 0x7fffffff;
		m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
	}
};

// src: PC_PDB_2019 0x141f9c600
struct hknpShapeCastQuery
{
	hknpCollisionFilter* m_filter;
	hknpQueryFilterData m_filterData;
	unsigned char m_levelOfDetail;
	const hknpShape* m_shape;
	hkcdRay m_ray;
	float m_accuracy;
	float m_startTolerance;
	float m_hitTolerance;
	const hknpBody* m_body;

	hknpShapeCastQuery();
	void setShapeAndEndPoints(const hknpShape& shape, const hkVector4f& from, const hkVector4f& to);
};

// src: PC_PDB_2019 0x141f9c600
struct hknpClosestHitCollector
{
	const void* m_vtable;
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
	hknpCollisionResult m_hit;
	hkBool m_hasHit;

	hknpClosestHitCollector()
	{
		m_vtable = (const void*)DAT_142c4a818;
		m_hints = 0;
		reset();
	}

	void reset()
	{
		m_earlyOutThreshold.m_real = g_vectorfConstants[HK_QUADREAL_HIGH];
		m_hit.m_queryType = 0;
		m_hit.m_hitResult = 0;
		m_hit.m_fraction = 3.40282e38f;
		m_hit.m_position.setZero();
		m_hit.m_normal.setZero();
		m_hit.m_queryBodyInfo.m_bodyId.m_value = 0x7fffffff;
		m_hit.m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
		m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hit.m_queryBodyInfo.m_shapeUserData = 0;
		m_hit.m_hitBodyInfo.m_bodyId.m_value = 0x7fffffff;
		m_hit.m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
		m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hit.m_hitBodyInfo.m_shapeUserData = 0;
		m_hasHit = false;
	}
    hknpClosestHitCollector(const hknpClosestHitCollector& rhs_) : m_vtable(rhs_.m_vtable), m_hints(rhs_.m_hints), m_earlyOutThreshold(rhs_.m_earlyOutThreshold), m_hit(rhs_.m_hit), m_hasHit(rhs_.m_hasHit) {  }
};

// src: PC_PDB_2019 0x141f9c600
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
};

enum hknpShapeTagCodecQueryType
{
	SHAPE_CAST = 2
};

// src: PC_PDB_2019 0x141f9c600
class hknpShapeTagCodec
{
	public:
		virtual ~hknpShapeTagCodec();
		virtual void reserved1();
		virtual void reserved2();
		virtual void reserved3();
		virtual void overrideInitialFilterData(hknpShapeTagCodecQueryType queryType, const hknpBody* body, const hknpShape* shape, hknpQueryFilterData* filterData);
};

// Private stand-in: only the fields this function reads are known, so they are reached by offset.
class hknpWorld
{
public:
	void castShape(const hknpShapeCastQuery& query, const hkRotationf& rotation, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* altCollector) const;
};

// src: PC_PDB_2019 0x141f9c600
class hknpVehicleLinearCastWheelCollide : public hkReferencedObject
{
	public:
		virtual hkBool castSingleWheel(const hknpVehicleInstance* vehicle, unsigned char wheelNum, hknpWorld* world, hknpCollisionResult& linearCastOutput) const;

		struct WheelState
		{
			hkAabb m_aabb;
			const hknpShape* m_shape;
			hkTransformf m_transform;
			hkVector4f m_to;
		};

	private:
		hkBool m_alreadyUsed;
		hkUint8 m_type;
		unsigned int m_wheelCollisionFilterInfo;
		hkArray<WheelState, hkContainerHeapAllocator> m_wheelStates;
		float m_maxExtraPenetration;
		float m_startPointTolerance;
		hknpBodyId m_chassisBody;
};

inline void setReciprocalWrapper(hkVector4f& dst, hkVector4fParameter src, __m128 zero)
{
	hkQuadFloat32& self = dst.m_quad;
	hkVector4fParameter a = src;
	const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(a.m_quad, zero);
	hkVector4f aNonZero = a;
	hkQuadFloat32 e;
	hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(e, aNonZero);
	hkQuadFloat32 huge = _mm_set_ps1(3.40282e38f);
	const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_quad), 31), 31);
	huge = _mm_xor_ps(_mm_castsi128_ps(mask), huge);
	self = _mm_or_ps(_mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, e));
}

inline void setRayEndPoints(hkcdRay& ray, const hkVector4f& from, const hkVector4f& to)
{
	hkVector4f direction;
	direction.setSub(to, from);
	direction.setXYZ_W(direction, hkVector4f::getConstant<HK_QUADREAL_1>());
	__m128 zero = _mm_setzero_ps();
	ray.m_direction.m_quad = _mm_andnot_ps(_mm_cmpeq_ps(direction.m_quad, zero), direction.m_quad);
	hkVector4f invDirection;
	setReciprocalWrapper(invDirection, ray.m_direction, zero);
	invDirection.setInt24W(_mm_movemask_ps(_mm_cmple_ps(zero, ray.m_direction.m_quad)) & 7);
	ray.m_invDirection = invDirection;
	ray.m_origin = from;
}

hknpShapeCastQuery::hknpShapeCastQuery()
{
	m_accuracy = 0.001f;
	m_filterData.m_materialId.m_value = 0xffff;
}

inline void hknpShapeCastQuery::setShapeAndEndPoints(const hknpShape& shape, const hkVector4f& from, const hkVector4f& to)
{
	m_filterData.m_collisionFilterInfo = 0;
	m_filterData.m_shapeUserData = 0;
	m_filter = 0;
	m_levelOfDetail = 0;
	m_body = 0;
	m_startTolerance = 0.0f;
	m_hitTolerance = 0.0f;
	m_shape = &shape;
	setRayEndPoints(m_ray, from, to);
}

// src: PC_PDB_2019 0x141f9c600
hkBool hknpVehicleLinearCastWheelCollide::castSingleWheel(const hknpVehicleInstance* vehicle, unsigned char wheelNum, hknpWorld* world, hknpCollisionResult& linearCastOutput) const
{
	(void)vehicle;

	const WheelState& wheel = m_wheelStates[wheelNum];
	hknpClosestHitCollector target;
	{
	  hknpShapeCastQuery query;
  	hkVector4f from = wheel.m_transform.getTranslation();
  	hkVector4f to = wheel.m_to;
  	query.setShapeAndEndPoints(*wheel.m_shape, from, to);

  	char* worldBytes = (char*)world;
  	hknpThreadSafetyCheck& threadSafetyCheck = *(hknpThreadSafetyCheck*)(worldBytes + 0x690);

  	hknpCollisionFilter* collisionFilter;
  	threadSafetyCheck.acquireReadAccess();
  	collisionFilter = *(hknpCollisionFilter**)(*(char**)(worldBytes + 0x150) + 0x5e8);
  	threadSafetyCheck.releaseReadAccess();
  	query.m_filter = collisionFilter;
  	query.m_filterData.m_collisionFilterInfo = m_wheelCollisionFilterInfo;
  	const hknpBody* body;

  	hknpBodyId chassisBody = m_chassisBody;
  	threadSafetyCheck.acquireReadAccess();
  	body = (const hknpBody*)(*(char**)(worldBytes + 0x20) + (long long)chassisBody.m_value * 0x90);
  	threadSafetyCheck.releaseReadAccess();
  	query.m_body = body;

  	hknpShapeTagCodec* shapeTagCodec;
  	threadSafetyCheck.acquireReadAccess();
  	shapeTagCodec = *(hknpShapeTagCodec**)(worldBytes + 0x638);
  	threadSafetyCheck.releaseReadAccess();

  	shapeTagCodec->overrideInitialFilterData(SHAPE_CAST, query.m_body, wheel.m_shape, &query.m_filterData);

  	world->castShape(query, wheel.m_transform.getRotation(), (hknpCollisionQueryCollector*)&target, 0);
	}

	hkBool result;
	if (target.m_hasHit)
	{
		linearCastOutput.m_position = target.m_hit.m_position;
		linearCastOutput.m_normal = target.m_hit.m_normal;
		linearCastOutput.m_fraction = target.m_hit.m_fraction;
		linearCastOutput.m_queryBodyInfo.m_bodyId.m_value = target.m_hit.m_queryBodyInfo.m_bodyId.m_value;
		linearCastOutput.m_queryBodyInfo.m_shapeMaterialId.m_value = target.m_hit.m_queryBodyInfo.m_shapeMaterialId.m_value;
		result = (hkBool)(true);
		linearCastOutput.m_queryBodyInfo.m_shapeKey = target.m_hit.m_queryBodyInfo.m_shapeKey;
		linearCastOutput.m_queryBodyInfo.m_shapeCollisionFilterInfo = target.m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo;
		linearCastOutput.m_queryBodyInfo.m_shapeUserData = target.m_hit.m_queryBodyInfo.m_shapeUserData;
		linearCastOutput.m_hitBodyInfo.m_bodyId.m_value = target.m_hit.m_hitBodyInfo.m_bodyId.m_value;
		linearCastOutput.m_hitBodyInfo.m_shapeMaterialId.m_value = target.m_hit.m_hitBodyInfo.m_shapeMaterialId.m_value;
		linearCastOutput.m_hitBodyInfo.m_shapeKey = target.m_hit.m_hitBodyInfo.m_shapeKey;
		linearCastOutput.m_hitBodyInfo.m_shapeCollisionFilterInfo = target.m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo;
		linearCastOutput.m_hitBodyInfo.m_shapeUserData = target.m_hit.m_hitBodyInfo.m_shapeUserData;
		linearCastOutput.m_queryType = target.m_hit.m_queryType;
		linearCastOutput.m_hitResult = target.m_hit.m_hitResult;
	}
	else
	{
		result = false;
	}
	return result;
}
}   // namespace f4m_141f9c600

// @f4 0x141f9c8d0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f9c8d0 {
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  hkUint16 m_materialId;
  unsigned char m_qualityAndMotionProperties[22];
  hkUlong m_userData;
};
struct hknpMotion {
  void getPointVelocity(const hkVector4f &, hkVector4f &) const;
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkUint16 m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  unsigned m_solverId;
  hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
  hkUint16 m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
struct hknpMaterial {
  char m_nameAndFlags[16];
  unsigned char m_triggerType, m_triggerManifoldTolerance;
  hkHalf m_dynamicFriction;
  char m_contactProperties[60];
};
struct hknpMaterialLibrary {
  char m_signals[40];
  hkArray<hknpMaterial> m_entries;
};
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
  void *m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
  char m_state[168];
  const hknpBody &getBody(hknpBodyId id) const { return m_bodies[int(id.value())]; }
};
struct hknpMotionManager {
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  const hknpMotion &getMotion(hknpMotionId id) const { return m_motions[int(id.value())]; }
};
struct hknpWorld {
  char m_referenceObject[16];
  hknpBodyManager m_bodyManager;
  hknpMotionManager m_motionManager;
  char m_simulationState[1240];
  hknpMaterialLibrary *m_materialLibrary;
  char m_worldSettings[192];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.getBody(id);
    return body;
  }
  __forceinline const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpMotion &motion = m_motionManager.getMotion(id);
    return motion;
  }
  __forceinline const hknpMotion &getBodyMotion(hknpBodyId id) const {
    return getMotion(getBody(id).m_motionId);
  }
  __forceinline const hknpMaterialLibrary &getMaterialLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpMaterialLibrary &props = *m_materialLibrary;
    return props;
  }
};

struct hknpVehicleData : hkReferencedObject {
  struct WheelComponentParams {
    float m_radius, m_mass, m_width, m_friction, m_viscosityFriction, m_maxFriction;
    float m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration;
    char m_axle;
  };
  hkVector4f m_gravity;
  char m_numWheels;
  hkRotationf m_chassisOrientation;
  float m_torqueRollFactor, m_torquePitchFactor, m_torqueYawFactor, m_extraTorqueFactor;
  float m_maxVelocityForPositionalFriction, m_chassisUnitInertiaYaw, m_chassisUnitInertiaRoll;
  float m_chassisUnitInertiaPitch, m_frictionEqualizer, m_normalClippingAngleCos,
      m_maxFrictionSolverMassRatio;
  hkArray<WheelComponentParams> m_wheelParams;
  hkArray<signed char> m_numWheelsPerAxle;
};
struct hkContactPoint {
  hkVector4f m_position, m_separatingNormal;
};

struct hknpVehicleSuspension : hkReferencedObject {
  struct SuspensionWheelParameters {
    hkVector4f m_hardpointChassisSpace, m_directionChassisSpace;
    float m_length;
  };
  hkArray<SuspensionWheelParameters> m_wheelParams;
};
class hknpAction : public hkReferencedObject {
  hkUlong m_userData;
};
class hknpUnaryAction : public hknpAction {
public:
  hknpBodyId m_bodyId;
};
class hknpVehicleInstance : public hknpUnaryAction {
public:
  struct WheelInfo {
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    unsigned m_contactBodyId, m_contactShapeKey;
    hkVector4f m_hardPointWs, m_rayEndPointWs;
    float m_currentSuspensionLength;
    hkVector4f m_suspensionDirectionWs, m_spinAxisChassisSpace, m_spinAxisWs;
    hkQuaternionf m_steeringOrientationChassisSpace;
    float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle, m_skidEnergyDensity;
    float m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
  };

  hknpWorld *m_world;
  hknpVehicleData *m_data;
  void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
  hknpVehicleSuspension *m_suspension;
  void *m_aerodynamics, *m_wheelCollide, *m_tyreMarks, *m_velocityDamper;
  hkArray<WheelInfo> m_wheelsInfo;
};

struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned m_shapeKey, m_shapeCollisionFilterInfo;
    hkUlong m_shapeUserData;
  };
  hkVector4f m_position, m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
};
class hknpVehicleWheelCollide : public hkReferencedObject {
public:
  struct CollisionDetectionWheelOutput {
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    hknpBodyId m_contactBodyId;
    unsigned m_contactShapeKey;
    float m_currentSuspensionLength, m_suspensionClosingSpeed, m_suspensionScalingFactor;
  };
  virtual void init(const hknpVehicleInstance *);
  virtual void collideWheels(float, const hknpVehicleInstance *, CollisionDetectionWheelOutput *,
                             hknpWorld *);
  virtual void updateBeforeCollisionDetection(const hknpVehicleInstance *);
  virtual void addToWorld(hknpWorld *);
  virtual void removeFromWorld();
  virtual void setCollisionFilterInfo(unsigned);
  virtual void wheelCollideCallback(const hknpVehicleInstance *, unsigned char,
                                    CollisionDetectionWheelOutput &);
};
class hknpVehicleLinearCastWheelCollide : public hknpVehicleWheelCollide {
public:
  virtual hkBool castSingleWheel(const hknpVehicleInstance *, unsigned char, hknpWorld *,
                                 hknpCollisionResult &) const;
  virtual void getCollisionOutputFromCastResult(const hknpVehicleInstance *, unsigned char,
                                                const hknpCollisionResult &, hknpWorld *,
                                                CollisionDetectionWheelOutput &) const;
  virtual void getCollisionOutputWithoutHit(const hknpVehicleInstance *, unsigned char,
                                            CollisionDetectionWheelOutput &) const;
};
// src: PC_PDB_2019 0x141f9c8d0
void hknpVehicleLinearCastWheelCollide::getCollisionOutputFromCastResult(
    const hknpVehicleInstance *vehicle, unsigned char wheelNum,
    const hknpCollisionResult &linearCastOutput, hknpWorld *world,
    CollisionDetectionWheelOutput &output) const {

  float length = vehicle->m_suspension->m_wheelParams[wheelNum].m_length;

  const hknpVehicleInstance::WheelInfo &wheel = vehicle->m_wheelsInfo[wheelNum];
  const hknpBody &groundBody = world->getBody(linearCastOutput.m_hitBodyInfo.m_bodyId);
  const hknpMaterial &material = world->getMaterialLibrary().m_entries[groundBody.m_materialId];
  hkContactPoint &contact = output.m_contactPoint;
  contact.m_position = linearCastOutput.m_position;
  contact.m_separatingNormal = linearCastOutput.m_normal;
  contact.m_separatingNormal(3) = 0.0f;
  output.m_contactFriction = material.m_dynamicFriction.getReal();
  output.m_contactBodyId = linearCastOutput.m_hitBodyInfo.m_bodyId;
  output.m_contactShapeKey = linearCastOutput.m_hitBodyInfo.m_shapeKey;

  float radius = vehicle->m_data->m_wheelParams[wheelNum].m_radius;
  float hitDistance = linearCastOutput.m_fraction * (radius + length);
  output.m_currentSuspensionLength = hitDistance - radius;
  output.m_contactPoint.m_position.setAddMul(wheel.m_hardPointWs, wheel.m_suspensionDirectionWs,
                                             hkSimdFloat32::fromFloat(hitDistance));
  contact.m_separatingNormal(3) = output.m_currentSuspensionLength;

  hkSimdFloat32 cosAngle = wheel.m_suspensionDirectionWs.dot<3>(contact.m_separatingNormal);
  if (cosAngle < -hkSimdFloat32::fromFloat(vehicle->m_data->m_normalClippingAngleCos)) {
    hkVector4f chassis_velocity_at_contactPoint, groundVelocityAtContactPoint;
    const hknpBody &chassis = vehicle->m_world->getBody(vehicle->m_bodyId);
    vehicle->m_world->getMotion(chassis.m_motionId)
        .getPointVelocity(output.m_contactPoint.m_position, chassis_velocity_at_contactPoint);
    world->getBodyMotion(output.m_contactBodyId)
        .getPointVelocity(output.m_contactPoint.m_position, groundVelocityAtContactPoint);
    hkVector4f relativeVelocity;
    relativeVelocity.setSub(chassis_velocity_at_contactPoint, groundVelocityAtContactPoint);
    hkSimdFloat32 projected = relativeVelocity.dot<3>(contact.m_separatingNormal);
    hkSimdFloat32 inverse = -cosAngle.reciprocal();

    output.m_suspensionClosingSpeed = (projected * inverse).getReal();
    output.m_suspensionScalingFactor = inverse.getReal();
  } else if (cosAngle.isLessZero()) {
    getCollisionOutputWithoutHit(vehicle, wheelNum, output);
  } else {
    output.m_suspensionClosingSpeed = 0.0f;
    output.m_suspensionScalingFactor = 1.0f / vehicle->m_data->m_normalClippingAngleCos;
  }
}
}   // namespace f4m_141f9c8d0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f9cbf0
namespace f4m_141f9cbf0 {
struct TableEntry_141f9cbf0
{
    __m128 unk00; 
    __m128 unk10; 
    float value20; 
    uint32_t unk24; 
    uint32_t unk28; 
    uint32_t unk2c; 
};

struct Table_141f9cbf0
{
    void* unk00; 
    void* unk08; 
    TableEntry_141f9cbf0* entries; 
};

struct LargeEntry_141f9cbf0
{
    __m128 unk00; 
    __m128 unk10; 
    __m128 unk20; 
    __m128 unk30; 
    __m128 unk40; 
    __m128 unk50; 
    __m128 unk60; 
    __m128 unk70; 
    __m128 unk80; 
    __m128 unk90; 
    __m128 unka0; 
    __m128 unkb0; 
};

struct VectorComponents10_141f9cbf0
{
    float value10; 
    float value14; 
    float value18; 
    float value1c; 
};

union VectorBlock10_141f9cbf0
{
    __m128 vector; 
    VectorComponents10_141f9cbf0 values; 
};

struct Output_141f9cbf0
{
    __m128 unk00; 
    VectorBlock10_141f9cbf0 block10; 
    uint32_t unk20; 
    uint32_t unk24; 
    uint32_t unk28; 
    float unk2c; 
    uint32_t unk30; 
    float unk34; 
};

struct Context_141f9cbf0
{
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    void* unk30; 
    void* unk38; 
    void* unk40; 
    void* unk48; 
    void* unk50; 
    Table_141f9cbf0* table; 
    void* unk60; 
    void* unk68; 
    void* unk70; 
    void* unk78; 
    LargeEntry_141f9cbf0* elements; 
};

void FUN_141f9cbf0(void* unused, Context_141f9cbf0* context, uint8_t index, Output_141f9cbf0* out)
{
    Table_141f9cbf0* table = context->table;
    __m128 mask = _mm_setzero_ps();
    float scale = table->entries[index].value20;
    mask = _mm_castsi128_ps(_mm_insert_epi16(_mm_castps_si128(mask), 0x8000, 1));
    LargeEntry_141f9cbf0* element = &context->elements[index];
    out->unk24 = 0x7fffffff;
    uint32_t zero = out->unk24 ^ 0x7fffffff;
    __m128 broadcast = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(mask), 0));
    out->unk2c = scale;
    out->unk30 = zero;
    out->unk00 = element->unk40;
    __m128 shifted = _mm_xor_ps(broadcast, element->unk60);
    __m128 unpacked = _mm_unpackhi_ps(shifted, (&out->block10.vector)[0]);
    __m128 result = _mm_shuffle_ps(shifted, unpacked, 0xc4);
    out->block10.vector = result;
    out->unk20 = zero;
    (&out->unk34)[0] = 1.0f;
    out->block10.values.value1c = scale;
}
}   // namespace f4m_141f9cbf0
