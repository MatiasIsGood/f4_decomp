// src/f4staging/f4blk_141f90000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f98340
namespace f4m_141f98340 {
struct Object;

struct Object
{
    uint8_t pad0[0xfc];
    float mfc; // +0xfc
};


float FUN_141f98340(Object* apArg1)
{
    return apArg1->mfc;
}
}   // namespace f4m_141f98340

// @f4 0x141f98350
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f98350 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatThree
#undef hkSse_floatHalf
class hknpThreadSafetyCheck { public: void acquireReadAccess(); void releaseReadAccess(); };
class WorldReadAccess { hknpThreadSafetyCheck* check; public: WorldReadAccess(hknpThreadSafetyCheck& value):check(&value){check->acquireReadAccess();} ~WorldReadAccess(){check->releaseReadAccess();} };
struct hknpBodyId { int value; };
struct hknpMotionId { int value; };
class hknpBody { public: unsigned char unknown00[104]; hknpMotionId m_motionId; unsigned char unknown6c[36]; };
class hknpMotion { public: unsigned char unknown00[64]; hkVector4f m_linearVelocity; unsigned char unknown50[48]; };
struct hknpBodyManager { unsigned char unknown00[16]; hkArray<hknpBody> m_bodies; };
struct hknpMotionManager { unsigned char unknown00[8]; hkArray<hknpMotion> m_motions; };
class hknpWorld {
    unsigned char unknown00[16]; hknpBodyManager m_bodyManager;
    unsigned char unknown30[168]; hknpMotionManager m_motionManager;
    unsigned char unknownf0[1440]; mutable hknpThreadSafetyCheck m_threadSafetyCheck;
public:
    const hknpBody& getBody(hknpBodyId id) const { WorldReadAccess guard(m_threadSafetyCheck); return m_bodyManager.m_bodies[id.value]; }
    const hknpMotion& getMotion(hknpMotionId id) const { WorldReadAccess guard(m_threadSafetyCheck); return m_motionManager.m_motions[id.value]; }
};
class hknpAction : public hkReferencedObject { void* unknown10; };
class hknpUnaryAction : public hknpAction { public: hknpBodyId m_bodyId; };
class hknpVehicleInstance : public hknpUnaryAction { public: hknpWorld* m_world; virtual float calcKMPH() const; };
extern const float DAT_142c4b194,DAT_142d305c0;
// src: PC_PDB_2019 0x141f98350
float hknpVehicleInstance::calcKMPH() const {
    const hknpBody& body=m_world->getBody(m_bodyId);
    const hknpMotion& motion=m_world->getMotion(body.m_motionId);
    return motion.m_linearVelocity.length<3>().getReal()*DAT_142c4b194*DAT_142d305c0;
}
}   // namespace f4m_141f98350
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f98440
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f98440 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatThree
#undef hkSse_floatHalf
class hknpThreadSafetyCheck { public: void acquireReadAccess(); void releaseReadAccess(); };
class WorldReadAccess { hknpThreadSafetyCheck* check; public: WorldReadAccess(hknpThreadSafetyCheck& value):check(&value){check->acquireReadAccess();} ~WorldReadAccess(){check->releaseReadAccess();} };
struct hknpBodyId { int value; };
struct hknpMotionId { int value; };
class hknpBody { public: unsigned char unknown00[104]; hknpMotionId m_motionId; unsigned char unknown6c[36]; };
class hknpMotion { public: unsigned char unknown00[64]; hkVector4f m_linearVelocity; unsigned char unknown50[48]; };
struct hknpBodyManager { unsigned char unknown00[16]; hkArray<hknpBody> m_bodies; };
struct hknpMotionManager { unsigned char unknown00[8]; hkArray<hknpMotion> m_motions; };
class hknpWorld {
    unsigned char unknown00[16]; hknpBodyManager m_bodyManager;
    unsigned char unknown30[168]; hknpMotionManager m_motionManager;
    unsigned char unknownf0[1440]; mutable hknpThreadSafetyCheck m_threadSafetyCheck;
public:
    const hknpBody& getBody(hknpBodyId id) const { WorldReadAccess guard(m_threadSafetyCheck); return m_bodyManager.m_bodies[id.value]; }
    const hknpMotion& getMotion(hknpMotionId id) const { WorldReadAccess guard(m_threadSafetyCheck); return m_motionManager.m_motions[id.value]; }
};
class hknpAction : public hkReferencedObject { void* unknown10; };
class hknpUnaryAction : public hknpAction { public: hknpBodyId m_bodyId; };
class hknpVehicleInstance : public hknpUnaryAction { public: hknpWorld* m_world; virtual float calcMPH() const; };
extern const float DAT_142ea9a64,DAT_142d305c0;
// src: PC_PDB_2019 0x141f98440
float hknpVehicleInstance::calcMPH() const {
    const hknpBody& body=m_world->getBody(m_bodyId);
    const hknpMotion& motion=m_world->getMotion(body.m_motionId);
    return motion.m_linearVelocity.length<3>().getReal()*DAT_142ea9a64*DAT_142d305c0;
}
}   // namespace f4m_141f98440
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f98530
namespace f4m_141f98530 {
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;

struct hkVector4f
{
    __m128 m_quad;
};

struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

class hkpVelocityAccumulator
{
public:
    void setFixed()
    {
        m_type = 1;
        m_context = 0;
        m_gravityFactor = 0.0f;
        m_invMasses.m_quad = _mm_setzero_ps();
        m_linearVel.m_quad = _mm_setzero_ps();
        m_angularVel.m_quad = _mm_setzero_ps();
        m_scratch3.m_quad = _mm_setzero_ps();
        m_scratch0.m_quad = DAT_143828620;
        m_scratch1.m_quad = DAT_143828630;
        m_scratch2.m_quad = DAT_143828640;
    }

    uint8_t m_type;                 // 0x00
    uint8_t m_context;              // 0x01
    char pad02[2];
    uint32_t m_deactivationClass;   // 0x04
    float m_gravityFactor;          // 0x08
    char pad0c[4];
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70
};

class hknpUnaryAction
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void handleFixedGroundAccum(hknpBodyId ground, hkpVelocityAccumulator& accum);
};

class hknpVehicleInstance : public hknpUnaryAction
{
public:
    virtual void handleFixedGroundAccum(hknpBodyId ground, hkpVelocityAccumulator& accum);
};

// src: PC_PDB_2019 0x141f98530
void hknpVehicleInstance::handleFixedGroundAccum(hknpBodyId ground, hkpVelocityAccumulator& accum)
{
    accum.setFixed();
}
}   // namespace f4m_141f98530

// @f4 0x141f98860
namespace f4m_141f98860 {

struct hknpVehicleInstance;
struct hknpVehicleAerodynamics
{
    struct AerodynamicsDragOutput;
};
struct hknpMotion;

struct hknpBodyId
{
    uint32_t value;
};

struct __declspec(align(16)) hkpVelocityAccumulator
{
    uint8_t data[0x80];
};

struct __declspec(align(16)) hkpVehicleFrictionAxleParams
{
    hkVector4f vectors[3];
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint8_t field58;
    uint8_t padding[7];
};

struct __declspec(align(16)) hkpVehicleFrictionSolverParams
{
    hkpVehicleFrictionAxleParams axles[2];
    uint64_t fieldC0[2];
    hkpVelocityAccumulator chassisAccum;
    uint64_t field150[16];
};

struct ThreadSafetyWorld
{
    uint8_t padding0[0x20];
    uint8_t* bodies;
    uint8_t padding28[0xe0 - 0x28];
    uint8_t* motions;
};

struct hknpVehicleInstance
{
    struct StepResults;

    uint8_t padding0[0x18];
    int32_t m_bodyId;
    ThreadSafetyWorld* m_world;
    uint8_t padding28[0x78 - 0x28];
    const void* m_velocityDamper;

    void FUN_141f98860(
        float deltaTime,
        const hknpVehicleAerodynamics::AerodynamicsDragOutput& aerodynamicsDragInfo,
        const hkArray<float, hkContainerHeapAllocator>& suspensionForceAtWheel,
        const hkArray<float, hkContainerHeapAllocator>& totalLinearForceAtWheel,
        StepResults& vehicleResults);
};

struct hknpVehicleInstance::StepResults
{
    uint8_t data[0x380];
};

extern int DAT_145b02f18;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern "C" void* FUN_1414b2500(void*);
extern "C" void FUN_1414b2640(void*);
extern "C" void FUN_141f99360(
    const hknpVehicleInstance*, float,
    const hkArray<float, hkContainerHeapAllocator>&,
    const hkArray<float, hkContainerHeapAllocator>&,
    hknpBodyId*, hkpVehicleFrictionSolverParams&,
    hkpVelocityAccumulator*, hkpVelocityAccumulator*);
extern "C" void FUN_141f991c0(const hknpVehicleInstance*, hkpVehicleFrictionSolverParams&);
extern "C" void FUN_141f99cf0(
    const hknpVehicleInstance*, float,
    const hknpVehicleAerodynamics::AerodynamicsDragOutput&,
    hkpVehicleFrictionSolverParams&);
extern "C" void FUN_141f99ee0(
    const hknpVehicleInstance*, float, hkpVehicleFrictionSolverParams&,
    const void*);
extern "C" void FUN_141f99f90(
    const hknpVehicleInstance*, float,
    const hkArray<float, hkContainerHeapAllocator>&, hknpBodyId*,
    hkpVehicleFrictionSolverParams&, hkVector4f*);
extern "C" void FUN_141f9a520(
    const hknpVehicleInstance*, float, hknpBodyId*,
    hkpVehicleFrictionSolverParams&, hkVector4f*, hkVector4f*);
extern "C" void FUN_141f9a870(
    const hknpVehicleInstance*, float, hkpVelocityAccumulator&,
    const hknpMotion&);
extern "C" void FUN_141f9a980(const hknpVehicleInstance*, float, hkpVelocityAccumulator&);
extern "C" void FUN_141f9a9d0(const hknpVehicleInstance*, float, hkpVehicleFrictionSolverParams&);
extern "C" void FUN_141f9aa20(
    const hknpVehicleInstance*, hkpVelocityAccumulator&,
    hknpVehicleInstance::StepResults&);
extern "C" void FUN_141f9ab40(
    const hknpVehicleInstance*, float,
    const hkpVehicleFrictionAxleParams*, hknpBodyId*,
    hknpVehicleInstance::StepResults&, hkVector4f*, hkVector4f*);
extern "C" void FUN_141f9ae20(
    const hknpVehicleInstance*, float, hknpBodyId*,
    const hkpVehicleFrictionSolverParams&);

void hknpVehicleInstance::FUN_141f98860(
    float deltaTime,
    const hknpVehicleAerodynamics::AerodynamicsDragOutput& aerodynamicsDragInfo,
    const hkArray<float, hkContainerHeapAllocator>& suspensionForceAtWheel,
    const hkArray<float, hkContainerHeapAllocator>& totalLinearForceAtWheel,
    StepResults& vehicleResults)
{
    ThreadSafetyWorld* world;
    void* monitor = TlsGetValue(static_cast<unsigned long>(DAT_145b02f18));
    uint8_t* position = *(uint8_t**)((uint8_t*)monitor + 8);
    if (position < *(uint8_t**)((uint8_t*)monitor + 0x18))
    {
        *(const char**)position = "TtSimulateVehicle";
        uint64_t timestamp = __rdtsc();
        *(uint32_t*)(position + 8) = (uint32_t)timestamp;
        *(uint8_t**)((uint8_t*)monitor + 8) = position + 0x10;
    }

    hkVector4f groundOriginalLinearVel[2];
    hkVector4f groundOriginalAngularVel[2];
    hkpVehicleFrictionSolverParams frictionParams;
    hkpVelocityAccumulator groundAccum[2];
    hkpVelocityAccumulator groundAccumAtIntegration[2];

    __m128 zeroVector = _mm_setzero_ps();
    uint64_t zeroValue = 0;
    hkpVehicleFrictionAxleParams* axle = frictionParams.axles;
    for (int64_t axleIndex = 0; axleIndex < 2; ++axleIndex, ++axle)
    {
        _mm_store_ps((float*)&axle->vectors[0], zeroVector);
        _mm_store_ps((float*)&axle->vectors[1], zeroVector);
        _mm_store_ps((float*)&axle->vectors[2], zeroVector);
        axle->field40 = zeroValue;
        axle->field48 = zeroValue;
        axle->field50 = zeroValue;
        axle->field58 = 0;
        axle->field30 = zeroValue;
        axle->field38 = zeroValue;
    }

    hknpBodyId groundBody[2];
    groundBody[0].value = 0x7fffffff;
    groundBody[1].value = 0x7fffffff;

    FUN_141f99360(
        this, deltaTime, suspensionForceAtWheel, totalLinearForceAtWheel,
        groundBody, frictionParams, groundAccum, groundAccumAtIntegration);
    FUN_141f991c0(this, frictionParams);
    FUN_141f99cf0(this, deltaTime, aerodynamicsDragInfo, frictionParams);
    FUN_141f99ee0(this, deltaTime, frictionParams, m_velocityDamper);
    FUN_141f99f90(
        this, deltaTime, suspensionForceAtWheel, groundBody, frictionParams,
        (hkVector4f*)((uint8_t*)&vehicleResults + 0x70));
    FUN_141f9a520(
        this, deltaTime, groundBody, frictionParams,
        groundOriginalLinearVel, groundOriginalAngularVel);

    struct PtrHolder
    {
        uint8_t* value;
    };
    PtrHolder groundHolder;
    int64_t bodyIndex;
    world = m_world;
    bodyIndex = (int64_t)m_bodyId;
    FUN_1414b2500((uint8_t*)m_world + 0x690);
    groundHolder.value = (uint8_t*)world->bodies + bodyIndex * 144;
    FUN_1414b2640((uint8_t*)world + 0x690);

    world = m_world;
    groundHolder.value = (uint8_t*)(int64_t)*(const int32_t*)(groundHolder.value + 0x68);
    FUN_1414b2500((uint8_t*)world + 0x690);
    groundHolder.value = (uint8_t*)world->motions + (int64_t)groundHolder.value * 128;
    FUN_1414b2640((uint8_t*)world + 0x690);

    FUN_141f9a870(this, deltaTime, frictionParams.chassisAccum, *(const hknpMotion*)groundHolder.value);
    FUN_141f9a980(this, deltaTime, frictionParams.chassisAccum);
    FUN_141f9a9d0(this, deltaTime, frictionParams);
    FUN_141f9aa20(this, frictionParams.chassisAccum, vehicleResults);
    FUN_141f9ab40(
        this, deltaTime, frictionParams.axles, groundBody, vehicleResults,
        groundOriginalLinearVel, groundOriginalAngularVel);
    FUN_141f9ae20(this, deltaTime, groundBody, frictionParams);

    monitor = TlsGetValue(static_cast<unsigned long>(DAT_145b02f18));
    position = *(uint8_t**)((uint8_t*)monitor + 8);
    if (position < *(uint8_t**)((uint8_t*)monitor + 0x18))
    {
        *(const char**)position = "Et";
        uint64_t timestamp = __rdtsc();
        *(uint32_t*)(position + 8) = (uint32_t)timestamp;
        *(uint8_t**)((uint8_t*)monitor + 8) = position + 0x10;
    }
}
}   // namespace f4m_141f98860

// @f4 0x141f98d40
namespace f4m_141f98d40 {
typedef void (*Callback5V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141f98d40(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  *(uint8_t *)(argument3 + 0xd) = *(uint8_t *)(argument1 + 0xf4);
  ((Callback5V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x30) + 0x20)))((uint64_t)(*(int64_t **)(argument1 + 0x30)), (uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0xd8)), (uint64_t)(argument3))
  ;
  *(uint8_t *)(argument1 + 0xf4) = *(uint8_t *)(argument3 + 0xd);
  return;
}
}   // namespace f4m_141f98d40

// @f4 0x141f98f20
namespace f4m_141f98f20 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141f98f20(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  uint8_t value1;

  value1 = *(uint8_t *)(*(int64_t *)(argument1 + 0x28) + 0x20);
  *(uint8_t *)(argument3 + 0x10) = value1;
  *(uint8_t *)(argument3 + 0x11) = *(uint8_t *)(argument1 + 0x118);
  *(uint8_t *)(argument3 + 0x12) = *(uint8_t *)(argument1 + 0x119);
  *(uint8_t *)(argument3 + 0x13) = *(uint8_t *)(argument1 + 0x11a);
  *(uint32_t *)(argument3 + 0x14) = *(uint32_t *)(argument1 + 0x11c);
  ((Callback4V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x48) + 0x20)))((uint64_t)(*(int64_t **)(argument1 + 0x48)), (uint64_t)(value1), (uint64_t)(argument1), (uint64_t)(argument3));
  *(uint8_t *)(argument1 + 0x118) = *(uint8_t *)(argument3 + 0x11);
  *(uint8_t *)(argument1 + 0x119) = *(uint8_t *)(argument3 + 0x12);
  *(uint8_t *)(argument1 + 0x11a) = *(uint8_t *)(argument3 + 0x13);
  *(uint32_t *)(argument1 + 0x11c) = *(uint32_t *)(argument3 + 0x14);
  return;
}
}   // namespace f4m_141f98f20

// @f4 0x141f98fb0
namespace f4m_141f98fb0 {
// src: PC_PDB_2019 0x141f98fb0

class hknpVehicleInstance;

class hknpVehicleDriverInput {
public:
    struct FilteredDriverInputOutput {
        float m_acceleratorPedalInput;
        float m_brakePedalInput;
        float m_steeringWheelInput;
        char m_handbrakeOn;
        char m_tryingToReverse;
    };
};

class hknpVehicleTransmission {
public:
    struct TransmissionOutput {
        float m_transmissionRPM;
        float m_mainTransmittedTorque;
        float* m_wheelsTransmittedTorque;
        char m_numWheelsTramsmittedTorque;
        char m_isReversing;
        char m_currentGear;
        char m_delayed;
        float m_clutchDelayCountdown;
    };
};

class hknpVehicleEngine {
public:
    struct EngineOutput {
        float m_torque;
        float m_rpm;
    };

    virtual ~hknpVehicleEngine();
    virtual void _slot1();
    virtual void _slot2();
    virtual void _slot3();
    virtual void calcEngineInfo(
        float deltaTime,
        const hknpVehicleInstance* vehicle,
        const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo,
        const hknpVehicleTransmission::TransmissionOutput& transmissionInfo,
        EngineOutput& engineOutput);
};

class hknpVehicleInstance {
public:
    char m_pad00[0x40];
    hknpVehicleEngine* m_engine;
    char m_pad48[0xf8 - 0x48];
    float m_torque;
    float m_rpm;
    char m_pad100[288 - 0x100];

protected:
    void updateEngine(
        float deltaTime,
        const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo,
        const hknpVehicleTransmission::TransmissionOutput& transmissionInfo);
};

void hknpVehicleInstance::updateEngine(
    float deltaTime,
    const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo,
    const hknpVehicleTransmission::TransmissionOutput& transmissionInfo)
{
    hknpVehicleEngine::EngineOutput engineInfo;
    engineInfo.m_rpm = m_rpm;
    engineInfo.m_torque = m_torque;

    m_engine->calcEngineInfo(deltaTime, this, filteredDriverInputInfo, transmissionInfo, engineInfo);

    m_rpm = engineInfo.m_rpm;
    m_torque = engineInfo.m_torque;
}
}   // namespace f4m_141f98fb0
