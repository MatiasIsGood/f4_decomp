// src/f4staging/f4blk_141f90000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x141f9d0f0
namespace f4m_141f9d0f0 {
struct HashSlot_141f94f20;
struct HashTable_141f94f20;

struct HashSlot_141f9d0f0
{
    uint32_t value;
};

struct HashTable_141f9d0f0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f94f20*,void*,HashTable_141f94f20*,int,int);

HashSlot_141f9d0f0* FUN_141f9d0f0(HashTable_141f9d0f0* table, HashSlot_141f9d0f0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f94f20*)slot, key, (HashTable_141f94f20*)table, capacity, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f9d0f0

// @f4 0x141f9d140
namespace f4m_141f9d140 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f9d140 {
    uint8_t unk00[128];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f9d140
template <>
void hkArrayBase<Elem_141f9d140>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f9d140)));
    }
    m_size = n;
}
}   // namespace f4m_141f9d140

// @f4 0x141f9d230
namespace f4m_141f9d230 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141f9d230 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141f9d230 {
    uint8_t unk00[128];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f9d230
template <>
void hkArray<Elem_141f9d230, Alloc_141f9d230>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f9d230::get(), this, newCap, static_cast<int>(sizeof(Elem_141f9d230)));
    }
    m_size = n;
}
}   // namespace f4m_141f9d230

// @f4 0x141f9d2e0
namespace f4m_141f9d2e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141f9d2e0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f9d2e0

// @f4 0x141f9d300
namespace f4m_141f9d300 {
// Empty stub: returns immediately without touching any state.
void FUN_141f9d300() {
}
}   // namespace f4m_141f9d300

// @f4 0x141f9d310
namespace f4m_141f9d310 {
// Empty stub: returns immediately without touching any state.
void FUN_141f9d310() {
}
}   // namespace f4m_141f9d310

// @f4 0x141f9d320
namespace f4m_141f9d320 {
// Empty stub: returns immediately without touching any state.
void FUN_141f9d320() {
}
}   // namespace f4m_141f9d320

// @f4 0x141f9d330
namespace f4m_141f9d330 {
// Empty stub: returns immediately without touching any state.
void FUN_141f9d330() {
}
}   // namespace f4m_141f9d330

// @f4 0x141f9d340
namespace f4m_141f9d340 {
// src: PC_PDB_2019 0x141f9d340
class hknpVehicleRayCastWheelCollide {
public:
    virtual void setCollisionFilterInfo(unsigned int);
};

void hknpVehicleRayCastWheelCollide::setCollisionFilterInfo(unsigned int value)
{
    *reinterpret_cast<unsigned int*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x14) = value;
}
}   // namespace f4m_141f9d340

// @f4 0x141f9d500
namespace f4m_141f9d500 {
class hkVector4f {
public:
    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }
    __m128 m_quad;
};
class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};
struct hknpVehicleData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    signed char m_numWheels;   // 20
};
struct hknpVehicleWheelInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    hkVector4f m_hardPointWs;     // 30
    hkVector4f m_rayEndPointWs;   // 40
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
};
class hknpVehicleInstance {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    hknpVehicleData* m_data;      // 28
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    hknpVehicleWheelInfo* m_wheelsInfo;   // 80 (hkArray data)
};
class hknpVehicleRayCastWheelCollide {
public:
    virtual void calcWheelsAABB(const hknpVehicleInstance* vehicle, hkAabb& aabbOut) const;
};

// src: PC_PDB_2019 0x141f9d500
void hknpVehicleRayCastWheelCollide::calcWheelsAABB(const hknpVehicleInstance* vehicle, hkAabb& aabbOut) const {
    aabbOut.m_min.setMin(vehicle->m_wheelsInfo[0].m_hardPointWs, vehicle->m_wheelsInfo[0].m_rayEndPointWs);
    aabbOut.m_max.setMax(vehicle->m_wheelsInfo[0].m_hardPointWs, vehicle->m_wheelsInfo[0].m_rayEndPointWs);
    for (int i = 1; i < vehicle->m_data->m_numWheels; i++) {
        const hknpVehicleWheelInfo& wi = vehicle->m_wheelsInfo[i];
        aabbOut.m_min.setMin(aabbOut.m_min, wi.m_rayEndPointWs);
        aabbOut.m_min.setMin(aabbOut.m_min, wi.m_hardPointWs);
        aabbOut.m_max.setMax(aabbOut.m_max, wi.m_rayEndPointWs);
        aabbOut.m_max.setMax(aabbOut.m_max, wi.m_hardPointWs);
    }
}
}   // namespace f4m_141f9d500

// @f4 0x141f9d710
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f9d710 {
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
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
  hkUint16 m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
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
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
  void *m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
  char m_state[168];
  const hknpBody &getBody(hknpBodyId id) const {
    return m_bodies[int(id.value())];
  }
};
struct hknpMotionManager {
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  const hknpMotion &getMotion(hknpMotionId id) const {
    return m_motions[int(id.value())];
  }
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
    float m_radius, m_mass, m_width, m_friction, m_viscosityFriction,
        m_maxFriction;
    float m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration;
    char m_axle;
  };
  hkVector4f m_gravity;
  char m_numWheels;
  hkRotationf m_chassisOrientation;
  float m_torqueRollFactor, m_torquePitchFactor, m_torqueYawFactor,
      m_extraTorqueFactor;
  float m_maxVelocityForPositionalFriction, m_chassisUnitInertiaYaw,
      m_chassisUnitInertiaRoll;
  float m_chassisUnitInertiaPitch, m_frictionEqualizer,
      m_normalClippingAngleCos, m_maxFrictionSolverMassRatio;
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
    float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle,
        m_skidEnergyDensity;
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
    float m_currentSuspensionLength, m_suspensionClosingSpeed,
        m_suspensionScalingFactor;
  };
};
class hknpClosestHitCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &);
  virtual bool hasHit() const;
  virtual int getNumHits() const;
  virtual const hknpCollisionResult *getHits() const;
};
class hknpVehicleRayCastWheelCollide : public hknpVehicleWheelCollide {
public:
  virtual void getCollisionOutputFromCastResult(
      const hknpVehicleInstance *vehicle, unsigned char wheelInfoNum,
      const hknpClosestHitCollector &rayCastOutput,
      CollisionDetectionWheelOutput &cdInfo, hknpWorld *world) const;
};

// src: PC_PDB_2019 0x141f9d710
void hknpVehicleRayCastWheelCollide::getCollisionOutputFromCastResult(
    const hknpVehicleInstance *vehicle, unsigned char wheelInfoNum,
    const hknpClosestHitCollector &rayCastOutput,
    CollisionDetectionWheelOutput &cdInfo, hknpWorld *world) const {

  const hknpVehicleInstance::WheelInfo &wheel =
      vehicle->m_wheelsInfo[wheelInfoNum];
  float length = vehicle->m_suspension->m_wheelParams[wheelInfoNum].m_length;
  cdInfo.m_contactPoint.m_separatingNormal.setXYZ(
      rayCastOutput.getHits()->m_normal);
  const unsigned &shapeKey = rayCastOutput.getHits()->m_hitBodyInfo.m_shapeKey;
  cdInfo.m_contactShapeKey = shapeKey;
  cdInfo.m_contactBodyId = rayCastOutput.getHits()->m_hitBodyInfo.m_bodyId;

  float radius = vehicle->m_data->m_wheelParams[wheelInfoNum].m_radius;
  float hitDistance = rayCastOutput.getHits()->m_fraction * (radius + length);
  cdInfo.m_currentSuspensionLength = hitDistance - radius;
  cdInfo.m_contactPoint.m_position.setAddMul(
      wheel.m_hardPointWs, wheel.m_suspensionDirectionWs,
      hkSimdFloat32::fromFloat(hitDistance));
  cdInfo.m_contactPoint.m_separatingNormal(3) =
      cdInfo.m_currentSuspensionLength;

  const hknpBody &groundBody = world->getBody(cdInfo.m_contactBodyId);
  const hknpMaterial &material =
      world->getMaterialLibrary().m_entries[groundBody.m_materialId];
  cdInfo.m_contactFriction = material.m_dynamicFriction.getReal();

  hkSimdFloat32 cosAngle = wheel.m_suspensionDirectionWs.dot<3>(
      cdInfo.m_contactPoint.m_separatingNormal);
  if (cosAngle <
      -hkSimdFloat32::fromFloat(vehicle->m_data->m_normalClippingAngleCos)) {
    hkVector4f chassis_velocity_at_contactPoint, groundVelocityAtContactPoint;
    const hknpBody &chassis = vehicle->m_world->getBody(vehicle->m_bodyId);
    vehicle->m_world->getMotion(chassis.m_motionId)
        .getPointVelocity(cdInfo.m_contactPoint.m_position,
                          chassis_velocity_at_contactPoint);
    world->getBodyMotion(cdInfo.m_contactBodyId)
        .getPointVelocity(cdInfo.m_contactPoint.m_position,
                          groundVelocityAtContactPoint);
    hkVector4f relativeVelocity;
    relativeVelocity.setSub(chassis_velocity_at_contactPoint,
                            groundVelocityAtContactPoint);
    hkSimdFloat32 projected =
        relativeVelocity.dot<3>(cdInfo.m_contactPoint.m_separatingNormal);
    hkSimdFloat32 inverse = -cosAngle.reciprocal();

    cdInfo.m_suspensionClosingSpeed = (projected * inverse).getReal();
    cdInfo.m_suspensionScalingFactor = inverse.getReal();
  } else {
    cdInfo.m_suspensionClosingSpeed = 0.0f;
    cdInfo.m_suspensionScalingFactor =
        1.0f / vehicle->m_data->m_normalClippingAngleCos;
  }
}
}   // namespace f4m_141f9d710
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f9da10
namespace f4m_141f9da10 {
struct FloatEntry_141f9da10
{
    uint8_t unk00[0x20];            
    float unk20;                    
    uint8_t unk24[0x0c];            
};

struct TableHolder_141f9da10
{
    uint8_t unk00[0x10];            
    FloatEntry_141f9da10* unk10;    
};

struct BoneRecord_141f9da10
{
    uint8_t unk00[0x40];            
    __m128 unk40;                   
    uint8_t unk50[0x10];            
    __m128 unk60;                   
    uint8_t unk70[0x50];            
};

struct Input_141f9da10
{
    uint8_t unk00[0x58];                     
    TableHolder_141f9da10* unk58;            
    uint8_t unk60[0x20];                     
    BoneRecord_141f9da10* unk80;             
};

struct Output_141f9da10
{
    __m128 unk00;     
    __m128 unk10;     
    uint32_t unk20;   
    uint32_t unk24;   
    uint32_t unk28;   
    float unk2c;      
    uint32_t unk30;   
    float unk34;      
};

void FUN_141f9da10(void* unused, Input_141f9da10* input, uint8_t index, Output_141f9da10* out)
{
    float value = input->unk58->unk10[index].unk20;
    BoneRecord_141f9da10* bone = &input->unk80[index];

    out->unk24 = 0x7fffffff;
    out->unk2c = value;
    out->unk30 = 0;
    out->unk00 = bone->unk40;

    __m128 zero = _mm_setzero_ps();
    __m128i bits = _mm_insert_epi16(_mm_castps_si128(zero), 0x8000, 1);
    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(bits, 0));
    __m128 negated = _mm_xor_ps(signMask, bone->unk60);
    __m128 swapped = _mm_unpackhi_ps(negated, (&out->unk10)[0]);
    out->unk10 = _mm_shuffle_ps(negated, swapped, 0xC4);

    out->unk20 = 0;
    out->unk34 = 1.0f;
    out->unk10.m128_f32[3] = value;
}
}   // namespace f4m_141f9da10

// @f4 0x141f9daa0
namespace f4m_141f9daa0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// scoped read access on the world's thread-safety check (stand-in name)
struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 hknpBodyId
struct hknpBodyId { int m_serialAndIndex; };
// src: PC_PDB_2019 hknpMotionId
struct hknpMotionId { int m_value; };

struct hknpBody
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    hknpMotionId m_motionId;    // 0x68
    uint32_t unk06C;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
};

struct hknpMotion
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
};

class hknpWorld
{
public:
    const hknpBody& getBody_141f9daa0(hknpBodyId id) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[id.m_serialAndIndex];
    }

    const hknpMotion& getMotion_141f9daa0(hknpMotionId id) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_motions[id.m_value];
    }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    hknpBody* m_bodies;                         // 0x20 (m_bodyManager.m_bodies)
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    hknpMotion* m_motions;                      // 0xe0 (m_motionManager.m_motions)
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x141f9daa0
const hknpMotion* _getMotion(const hknpWorld* world, hknpBodyId bodyId)
{
    const hknpBody& body = world->getBody_141f9daa0(bodyId);
    return &world->getMotion_141f9daa0(body.m_motionId);
}
}   // namespace f4m_141f9daa0

// @f4 0x141f9dc90
namespace f4m_141f9dc90 {
struct Object;

struct Object
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    unsigned char m10;
    int8_t pad11[0x37];
    void* m48;
    uint32_t m50;
    unsigned int m54;
};

extern uint8_t DAT_142ea9cb8[];
extern unsigned char DAT_142ea9d08[];
void FUN_141f9de00(Object*, void*);
void FUN_141f9e200(Object*, void*);

Object* FUN_141f9dc90(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 1;
    (&apArg1->m48)[0] = 0;
    (&apArg1->m50)[0] = 0;
    (&apArg1->m54)[0] = 0x80000000;
    void* vft = DAT_142ea9cb8;
    Object* self = apArg1;
    (&self->m0)[0] = vft;
    void* base;
    base = apArg2;
    FUN_141f9e200(self, base);
    self->m0 = DAT_142ea9d08;
    self->m10 = 2;
    FUN_141f9de00(self, base);
    return self;
}
}   // namespace f4m_141f9dc90

// @f4 0x141f9dd00
namespace f4m_141f9dd00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142ea9d08[];

Object* FUN_141f9dd00(Object* apArg1)
{
    apArg1->m10 = 2;
    apArg1->m0 = DAT_142ea9d08;
    return apArg1;
}
}   // namespace f4m_141f9dd00

// @f4 0x141f9dd20
namespace f4m_141f9dd20 {
class hkaAnimatedReferenceFrame:public hkReferencedObject {
public:
 enum hkaReferenceFrameTypeEnum {REFERENCE_FRAME_DEFAULT};hkEnum<hkaReferenceFrameTypeEnum,signed char> m_frameType;
 virtual void getReferenceFrame(float,hkQsTransformf&)const=0;
 virtual void getDeltaReferenceFrame(float,float,int,hkQsTransformf&,float,float)const=0;
 virtual float getDuration()const=0;
};
class hkaDefaultAnimatedReferenceFrame:public hkaAnimatedReferenceFrame {
 hkVector4f m_up,m_forward;float m_duration;hkArray<hkVector4f,hkContainerHeapAllocator> m_referenceFrameSamples;
public:virtual float getDuration()const;
};
class hkaParameterizedReferenceFrame:public hkaDefaultAnimatedReferenceFrame {};
class hkaAngularReferenceFrame:public hkaParameterizedReferenceFrame {
 float m_topAngle,m_radius;
public:virtual void getParameters(hkVector4f&)const;
};
// src: PC_PDB_2019 0x141f9dd20
void hkaAngularReferenceFrame::getParameters(hkVector4f& outParamVec)const {
 float durationValue=getDuration(); hkSimdFloat32 radius;radius.setFromFloat(m_radius); hkSimdFloat32 duration;duration.setFromFloat(durationValue); hkSimdFloat32 invDuration;invDuration.setReciprocal<HK_ACC_23_BIT,HK_DIV_IGNORE>(duration);
 hkSimdFloat32 angle;angle.setFromFloat(m_topAngle);
 hkSimdFloat32 absAngle;absAngle.setAbs(angle);
 if(absAngle.isGreaterEqual(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {absAngle.mul(radius);angle.mul(invDuration);absAngle.mul(invDuration);} else {absAngle=invDuration;angle.setZero();absAngle.mul(radius);} outParamVec.set(angle,absAngle,hkSimdFloat32::getConstant<HK_QUADREAL_0>(),hkSimdFloat32::getConstant<HK_QUADREAL_0>());
}
}   // namespace f4m_141f9dd20

// @f4 0x141f9ddc0
namespace f4m_141f9ddc0 {
// src: PC_PDB_2019 0x141f9ddc0

extern "C" const __m128 DAT_143828480;

// Stand-in for hkaAngularReferenceFrame (112 bytes): only the two fields
// this function reads.
class hkaAngularReferenceFrame
{
public:
    virtual float getDistanceCovered() const;

    char m_lead[0x58];
    float m_topAngle;   // +0x60
    float m_radius;     // +0x64
};

float hkaAngularReferenceFrame::getDistanceCovered() const
{
    __m128 k = DAT_143828480;
    __m128 a = _mm_load_ss(&m_topAngle);
    __m128 r = _mm_load_ss(&m_radius);
    a = _mm_shuffle_ps(a, a, 0);
    r = _mm_shuffle_ps(r, r, 0);
    r = _mm_add_ps(r, k);
    a = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(a), 1), 1));
    a = _mm_add_ps(a, k);
    a = _mm_mul_ps(a, r);
    return _mm_cvtss_f32(a);
}
}   // namespace f4m_141f9ddc0

// @f4 0x141f9de00
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f9de00 {
// Bind the stock Havok square-root constants used in this unit.
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const = 0;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const = 0;
    virtual float getDuration() const = 0;

protected:
    hkUint8 m_frameType;
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
    const hkVector4f& getUp() const { return m_up; }
    const hkVector4f& getForward() const { return m_forward; }
    int getNumSamples() const { return m_referenceFrameSamples.getSize(); }

protected:
    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f> m_referenceFrameSamples;
};

class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame
{
public:
    virtual void getParameters(hkVector4f& parameters) const = 0;
    virtual float getDistanceCovered() const = 0;
};

class hkaAngularReferenceFrame : public hkaParameterizedReferenceFrame
{
    void initialize(const hkaDefaultAnimatedReferenceFrame* frame);

    float m_angle;
    float m_radius;
};

class hkaParameterizeAnimationUtil
{
public:
    static hkBool computeTurnParameters(const hkaAnimatedReferenceFrame* frame, float sampleInterval,
                                        const hkVector4f& right, const hkVector4f& forward,
                                        const hkVector4f& up, float& angle, float& radius,
                                        hkVector4f& turnCenter);
    static void computeMovementDisplacement(const hkaAnimatedReferenceFrame* frame,
                                            const hkVector4f& up, hkVector4f& displacement);
};

extern "C" const float DAT_142ea9d50;

// src: PC_PDB_2019 0x141f9de00
void hkaAngularReferenceFrame::initialize(const hkaDefaultAnimatedReferenceFrame* frame)
{
    const int sampleCount = frame->getNumSamples();
    const float sampleInterval = frame->getDuration() / static_cast<float>(sampleCount);
    const hkVector4f& forward = frame->getForward();
    const hkVector4f& up = frame->getUp();
    hkVector4f right;
    const __m128 forwardDirection = forward.getQuad();
    const __m128 upDirection = up.getQuad();
    const int cycle = _MM_SHUFFLE(3, 0, 2, 1);
    const __m128 crossA = _mm_mul_ps(_mm_shuffle_ps(upDirection, upDirection, cycle), forwardDirection);
    const __m128 crossB = _mm_mul_ps(_mm_shuffle_ps(forwardDirection, forwardDirection, cycle), upDirection);
    const __m128 difference = _mm_sub_ps(crossA, crossB);
    right.m_quad = _mm_shuffle_ps(difference, difference, cycle);
    hkVector4f turnCenter;
    const hkBool turning = hkaParameterizeAnimationUtil::computeTurnParameters(
        frame, sampleInterval, right, forward, up, m_angle, m_radius, turnCenter);
    if (turning && hkMath::fabs(m_angle) >= DAT_142ea9d50)
        return;

    hkVector4f displacement;
    hkaParameterizeAnimationUtil::computeMovementDisplacement(frame, up, displacement);
    displacement.length<3>().store<1>(&m_radius);
    m_angle = 0.0f;
}
}   // namespace f4m_141f9de00
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f9dfa0
namespace f4m_141f9dfa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea9cb8[];
void FUN_141f9e5d0(void*, void*, int);

void* FUN_141f9dfa0(Object* apArg1, void* apArg2)
{
    FUN_141f9e5d0(apArg1, apArg2, 2);
    apArg1->m0 = DAT_142ea9cb8;
    return apArg1;
}
}   // namespace f4m_141f9dfa0
