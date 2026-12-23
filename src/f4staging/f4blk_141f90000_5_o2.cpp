// src/f4staging/f4blk_141f90000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f95060
namespace f4m_141f95060 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x668];
    unsigned char m690; // +0x690
};

void FUN_1414b2500(void*);
void FUN_1414b2640(void*);

void* FUN_141f95060(Object* apArg1)
{
    Object2* value = apArg1->m20;
    __int64 value2 = (__int64)apArg1->m18;
    FUN_1414b2500(&apArg1->m20->m690);
    void* value3 = (uint8_t*)value->m20 + (value2 * 144);
    FUN_1414b2640(&value->m690);
    return value3;
}
}   // namespace f4m_141f95060

// @f4 0x141f950c0
namespace f4m_141f950c0 {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry_1418a60a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1418a60a0
{
    Entry_1418a60a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(void*, void*, int);

void FUN_141f950c0(EntryArray_1418a60a0* array, const Entry_1418a60a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x20);

    Entry_1418a60a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141f950c0

// @f4 0x141f95120
namespace f4m_141f95120 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141f95120 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141f95120 {
    uint8_t unk00[8];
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

// src: PC_PDB_2019 0x141f95120
template <>
void hkArray<Elem_141f95120, Alloc_141f95120>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f95120::get(), this, newCap, static_cast<int>(sizeof(Elem_141f95120)));
    }
    m_size = n;
}
}   // namespace f4m_141f95120

// @f4 0x141f95650
namespace f4m_141f95650 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f95650 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f95650
template <>
hkResult hkArrayBase<Elem_141f95650>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f95650)));
    }
    return hkResult(0);
}
}   // namespace f4m_141f95650

// @f4 0x141f956a0
namespace f4m_141f956a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f956a0 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f956a0
template <>
void hkArrayBase<Elem_141f956a0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f956a0)));
    }
    m_size = n;
}
}   // namespace f4m_141f956a0

// @f4 0x141f95700
namespace f4m_141f95700 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141f95700 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141f95700 {
    uint8_t unk00[1];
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

// src: PC_PDB_2019 0x141f95700
template <>
void hkArray<Elem_141f95700, Alloc_141f95700>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f95700::get(), this, newCap, static_cast<int>(sizeof(Elem_141f95700)));
    }
    m_size = n;
}
}   // namespace f4m_141f95700

// @f4 0x141f957f0
namespace f4m_141f957f0 {
// src: PC_PDB_2019 (hknpThreadSafetyCheck: read access is taken around every body and motion lookup)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;

// The handles of a physics body and of a motion (0x7FFFFFFF is the invalid id).
struct hknpBodyId : public hkHandle<hkUint32, 0x7FFFFFFF, hknpBodyIdBaseDiscriminant>
{
};
struct hknpMotionId : public hkHandle<hkUint32, 0x7FFFFFFF, hknpMotionIdBaseDiscriminant>
{
};

// One physics body (0x90 bytes); only the members used here.
struct hknpBody
{
    const hkTransformf& getTransform() const { return m_transform; }

    hkTransformf     m_transform;   // 0x00
    unsigned char    unk40[0x28];
    hknpMotionId     m_motionId;    // 0x68
    unsigned char    unk6c[0x24];
};

// The motion of a body (0x80 bytes); only the members used here.
class hknpMotion
{
public:
    const hkVector4f& getLinearVelocity() const { return m_linearVelocity; }
    // The inverse mass is the fourth of the packed inverse inertia values.
    const hkSimdFloat32 getInverseMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(m_inverseInertia);
        return invInertia.getComponent<3>();
    }

    hkVector4f       m_centerOfMass;      // 0x00
    hkQuaternionf    m_orientation;       // 0x10
    hkHalf           m_inverseInertia[4]; // 0x20
    unsigned char    unk28[0x18];
    hkVector4f       m_linearVelocity;    // 0x40
    hkVector4f       m_angularVelocity;   // 0x50
    hkVector4f       m_previousStepLinearVelocity;    // 0x60
    hkVector4f       m_previousStepAngularVelocity;   // 0x70
};

// Holds read access to a physics world for its scope (the same scope class as the verified BGSWaterUpdateI::Add
// 0x1407d7f90; with acquire/release written by hand the world pointer lands in rdi instead of the game's rsi).
class hknpReadAccessScope
{
public:
    explicit hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

// The physics world (layout from the 2019 PC symbols; only the members used here).
class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }
    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_motions[motionId.value()];
    }

    unsigned char                  unk000[0x20];
    hkArray<hknpBody>              m_bodies;              // 0x20
    unsigned char                  unk030[0xb0];
    hkArray<hknpMotion>            m_motions;             // 0xe0
    unsigned char                  unk0f0[0x5a0];
    mutable hknpThreadSafetyCheck  m_threadSafetyCheck;   // 0x690
};

// src: PC_PDB_2019 hknpVehicleData (only the chassis orientation is used here)
class hknpVehicleData
{
public:
    unsigned char    unk00[0x30];
    hkRotationf      m_chassisOrientation;   // 0x30
};

// src: PC_PDB_2019 hknpVehicleInstance (0x120; its action base holds the chassis body id at 0x18)
class hknpVehicleInstance : public hkReferencedObject
{
public:

    // src: PC_PDB_2019 (kept copy 0x141f95060)
    const hkTransformf& getChassisTransform() const { return m_world->getBody(m_body).getTransform(); }

    hkUlong          m_userData;             // 0x10 (hknpAction)
    hknpBodyId       m_body;                 // 0x18
    hknpWorld*       m_world;                // 0x20
    hknpVehicleData* m_data;                 // 0x28
};

class hknpVehicleAerodynamics : public hkReferencedObject
{
public:
    struct AerodynamicsDragOutput
    {
        hkVector4f m_aerodynamicsForce;    // 0x00
        hkVector4f m_aerodynamicsTorque;   // 0x10
    };

    virtual void calcAerodynamics(const hkReal deltaTime, const hknpVehicleInstance* vehicle, AerodynamicsDragOutput& dragInfoOut) = 0;
};

// src: PC_PDB_2019 hknpVehicleDefaultAerodynamics (0x30)
class hknpVehicleDefaultAerodynamics : public hknpVehicleAerodynamics
{
public:
    virtual void calcAerodynamics(const hkReal deltaTime, const hknpVehicleInstance* vehicle, AerodynamicsDragOutput& dragInfoOut);
    virtual hkReal calcAerodynamicDrag(hkReal forwardVelocity) const;   // 0x141f959f0
    virtual hkReal calcAerodynamicLift(hkReal forwardVelocity) const;   // src: reasoned name (slot 6)

    hkReal     m_airDensity;        // 0x10
    hkReal     m_frontalArea;       // 0x14
    hkReal     m_dragCoefficient;   // 0x18
    hkReal     m_liftCoefficient;   // 0x1c
    hkVector4f m_extraGravityws;    // 0x20
};

// src: PC_PDB_2019 0x141f957f0
void hknpVehicleDefaultAerodynamics::calcAerodynamics(const hkReal deltaTime, const hknpVehicleInstance* vehicle, AerodynamicsDragOutput& dragInfoOut)
{
    const hkTransformf& chassisTransform = vehicle->getChassisTransform();

    hkVector4f forwardDir;
    forwardDir._setRotatedDir(chassisTransform.getRotation(), vehicle->m_data->m_chassisOrientation.getColumn<1>());
    hkVector4f upDir;
    upDir._setRotatedDir(chassisTransform.getRotation(), vehicle->m_data->m_chassisOrientation.getColumn<0>());

    // Q14: the body of hknpVehicleInstance::getChassisMotion (kept copy 0x141f94fd0) written out: the game inlines it
    // here, a one-file /Ob1 build keeps the call
    const hknpBody& chassis = vehicle->m_world->getBody(vehicle->m_body);
    const hknpMotion& motion = vehicle->m_world->getMotion(chassis.m_motionId);
    const hkSimdFloat32 forwardVelocity = forwardDir.dot<3>(motion.getLinearVelocity());

    const hkReal drag = calcAerodynamicDrag(forwardVelocity.getReal());
    const hkReal lift = calcAerodynamicLift(forwardVelocity.getReal());

    dragInfoOut.m_aerodynamicsForce.setMul(forwardDir, hkSimdFloat32::fromFloat(drag));
    dragInfoOut.m_aerodynamicsForce.addMul(upDir, hkSimdFloat32::fromFloat(lift));

    hkSimdFloat32 mass;
    mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(motion.getInverseMass());
    hkVector4f extraGravity;
    extraGravity.setMul(mass, m_extraGravityws);
    dragInfoOut.m_aerodynamicsForce.add(extraGravity);
    dragInfoOut.m_aerodynamicsTorque.setZero();
}
}   // namespace f4m_141f957f0

// @f4 0x141f959f0
namespace f4m_141f959f0 {
class hknpVehicleInstance;

class hknpVehicleAerodynamics : public hkReferencedObject
{
public:
    struct AerodynamicsDragOutput;
    virtual void calcAerodynamics(float deltaTime, const hknpVehicleInstance* vehicle, AerodynamicsDragOutput& output) = 0;
};

class hknpVehicleDefaultAerodynamics : public hknpVehicleAerodynamics
{
public:
    virtual float calcAerodynamicDrag(float forwardSpeed) const;

private:
    float m_airDensity;
    float m_frontalArea;
    float m_dragCoefficient;
    float m_liftCoefficient;
};

// src: PC_PDB_2019 0x141f959f0
float hknpVehicleDefaultAerodynamics::calcAerodynamicDrag(float forwardSpeed) const
{
    return (-0.5f * m_airDensity * m_dragCoefficient * m_frontalArea) * hkMath::fabs(forwardSpeed) * forwardSpeed;
}
}   // namespace f4m_141f959f0

// @f4 0x141f95a30
namespace f4m_141f95a30 {
// src: PC_PDB_2019 0x141f95a30

struct RatioSource
{
    unsigned char m_state[0x10];
    float m_a;
    float m_b;
    unsigned char m_gap[4];
    float m_c;
};

float FUN_141f95a30(const RatioSource* self, float x)
{
    return self->m_a * 0.5f * self->m_c * self->m_b * x * x;
}
}   // namespace f4m_141f95a30

// @f4 0x141f95a50
namespace f4m_141f95a50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e92f10[];

Object* FUN_141f95a50(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e92f10;
    return apArg1;
}
}   // namespace f4m_141f95a50

// @f4 0x141f95a70
namespace f4m_141f95a70 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_141f95a70(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141f95a70

// @f4 0x141f95aa0
namespace f4m_141f95aa0 {
// Quad of four floats the engine's math helpers work on.
typedef __m128 hkQuad;

namespace hkMath
{
hkQuad FUN_141f95aa0(const hkQuad& q);
}

// src: PC_PDB_2019 0x141f95aa0
hkQuad hkMath::FUN_141f95aa0(const hkQuad& q)
{
    __m128i i = _mm_castps_si128(q);
    i = _mm_slli_epi32(i, 1);
    i = _mm_srli_epi32(i, 1);
    return _mm_castsi128_ps(i);
}
}   // namespace f4m_141f95aa0

// @f4 0x141f95ac0
namespace f4m_141f95ac0 {
float FUN_141f95ac0(float value)
{
    float stored = value;
    __m128 bits = _mm_load_ss(&stored);
    bits = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(bits), 1), 1));
    return _mm_cvtss_f32(bits);
}
}   // namespace f4m_141f95ac0

// @f4 0x141f95ae0
namespace f4m_141f95ae0 {
// src: PC_PDB_2019 0x141f95ae0 (declaration types; members are read and written at byte offsets)

extern uint32_t DAT_145b02960;
extern uint8_t DAT_142e93200[];
extern "C" __declspec(dllimport) uint64_t __stdcall TlsGetValue(uint32_t);

uint8_t* FUN_141f95ae0(uint8_t* self)
{
    uint64_t v0;
    uint32_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint8_t* t5;
    t0 = DAT_145b02960;
    r1 = TlsGetValue(t0);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0x58);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    r4 = ((uint64_t (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x8))(t2, 0x20);
    t5 = *(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x8);
    if ((r4 != (uint64_t)0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)r4 + 0x8) = 0xffff0001u;
        *(uint64_t*)((uint8_t*)(uint8_t*)r4) = (uint64_t)DAT_142e93200;
        v0 = r4;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = *(uint32_t*)(self + 0x10);
    *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x14) = *(uint32_t*)(self + 0x14);
    *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x18) = (uint8_t)*(uint8_t*)(self + 0x18);
    *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x19) = (uint8_t)*(uint8_t*)(self + 0x19);
    return (uint8_t*)v0;
}
}   // namespace f4m_141f95ae0

// @f4 0x141f95b70
namespace f4m_141f95b70 {
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    char m_bool;
};

class hknpVehicleInstance;
class hknpVehicleDriverInputStatus
{
public:
    char pad[0x18];
    hkBool m_handbrake;     // 0x18
};

class hknpVehicleDriverInput
{
public:
    struct FilteredDriverInputOutput
    {
        float m_acceleratorPedalInput;  // 0x00
        float m_brakePedalInput;        // 0x04
        float m_steeringWheelInput;     // 0x08
        hkBool m_handbrakeOn;           // 0x0c
        hkBool m_tryingToReverse;       // 0x0d
    };

    virtual ~hknpVehicleDriverInput();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void calcDriverInput(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut) = 0;
};

class hknpVehicleDefaultAnalogDriverInput : public hknpVehicleDriverInput
{
public:
    virtual void calcDriverInput(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut);
    virtual float calcAccelerator(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut);   // 5
    virtual float calcBrake(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut);   // 6
    virtual hkBool calcReverse(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut);   // 7
    virtual float calcSteering(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut);   // 8
};

// src: PC_PDB_2019 0x141f95b70
void hknpVehicleDefaultAnalogDriverInput::calcDriverInput(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut)
{
    filteredInputOut.m_acceleratorPedalInput = calcAccelerator(deltaTime, vehicle, deviceStatus, filteredInputOut);
    filteredInputOut.m_brakePedalInput = calcBrake(deltaTime, vehicle, deviceStatus, filteredInputOut);
    filteredInputOut.m_steeringWheelInput = calcSteering(deltaTime, vehicle, deviceStatus, filteredInputOut);
    filteredInputOut.m_handbrakeOn = deviceStatus->m_handbrake;
    filteredInputOut.m_tryingToReverse = calcReverse(deltaTime, vehicle, deviceStatus, filteredInputOut);
}
}   // namespace f4m_141f95b70

// @f4 0x141f95c30
namespace f4m_141f95c30 {
// virtual float hknpVehicleDefaultAnalogDriverInput::calcAcceleratorInput(float deltaTime, hknpVehicleInstance const* vehicle,
//     hknpVehicleDriverInputAnalogStatus const* deviceStatus, hknpVehicleDriverInput::FilteredDriverInputOutput& input) const
// src: PC_PDB_2019 0x141f95c30
class hknpVehicleInstance
{
public:
    char pad[0x118];
    bool m_tryingToReverse;
};

class hknpVehicleDriverInputAnalogStatus
{
public:
    char pad[0x10];
    float m_positionX;
    float m_positionY;
    bool m_handbrakeButtonPressed;
    bool m_reverseButtonPressed;
};

class hknpVehicleDriverInput
{
public:
    struct FilteredDriverInputOutput
    {
        float m_acceleratorPedalInput;
        float m_brakePedalInput;
        float m_steeringWheelInput;
        bool m_handbrakeOn;
        bool m_tryingToReverse;
    };
};

class hknpVehicleDefaultAnalogDriverInput
{
public:
    virtual float calcAcceleratorInput(float deltaTime, const hknpVehicleInstance* vehicle,
                                       const hknpVehicleDriverInputAnalogStatus* deviceStatus,
                                       hknpVehicleDriverInput::FilteredDriverInputOutput& input) const;
    void* pad;
    float m_slopeChangePointX;
    float m_initialSlope;
    float m_deadZone;
    bool m_autoReverse;
};

// src: PC_PDB_2019 0x141f95c30
float hknpVehicleDefaultAnalogDriverInput::calcAcceleratorInput(float deltaTime, const hknpVehicleInstance* vehicle,
                                                                const hknpVehicleDriverInputAnalogStatus* deviceStatus,
                                                                hknpVehicleDriverInput::FilteredDriverInputOutput& input) const
{
    float acceleratorPedalInput = (vehicle->m_tryingToReverse && m_autoReverse) ? -deviceStatus->m_positionY : deviceStatus->m_positionY;
    if (!m_autoReverse && vehicle->m_tryingToReverse)
        return 1.0f;
    if (acceleratorPedalInput > 0.0f)
        return 0.0f;
    return acceleratorPedalInput * -1.0f;
}
}   // namespace f4m_141f95c30

// @f4 0x141f95cd0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f95cd0 {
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
  hkHalf m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  unsigned m_solverId;
  hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
  hkUint16 m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
struct hknpMaterialLibrary;
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireWriteAccess();
  void releaseWriteAccess();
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
template <> struct hknpThreadSafetyCheck::Accessor<1> {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
  ~Accessor() { m_owner.releaseWriteAccess(); }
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
    return m_motionManager.getMotion(id);
  }

};

struct hknpVehicleSuspension;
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
  char m_frictionDescription[0xf0];
  bool m_alreadyInitialised;
  virtual void init(const void *suspensionWheelParams, const hknpBody &, hknpMotion &);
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
class hknpVehicleInstance;
class hknpVehicleWheelCollide : public hkReferencedObject {
public:
  bool m_alreadyUsed;
  virtual void init(const hknpVehicleInstance *);
};
class hknpVehicleInstance : public hknpUnaryAction {
public:
  struct WheelInfo {
    void init();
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
  void *m_aerodynamics;
  hknpVehicleWheelCollide *m_wheelCollide;
  void *m_tyreMarks, *m_velocityDamper;
  hkArray<WheelInfo> m_wheelsInfo;
  float m_frictionStatus[18];
  void *m_deviceStatus;
  hkArray<hkBool> m_isFixed;
  float m_wheelsTimeSinceMaxPedalInput;
  hkBool m_tryingToReverse;
  float m_torque, m_rpm, m_mainSteeringAngle, m_mainSteeringAngleAssumingNoReduction;
  hkArray<float> m_wheelsSteeringAngle;
  hkBool m_isReversing;
  hkInt8 m_currentGear;
  hkBool m_delayed;
  float m_clutchDelayCountdown;
};
class hknpVehicleDriverInputAnalogStatus : public hkReferencedObject {
public:
    float m_positionX, m_positionY;
    hkBool m_handbrakeButtonPressed, m_reverseButtonPressed;
};
class hknpVehicleDriverInput : public hkReferencedObject {
public:
    struct FilteredDriverInputOutput {
        float m_acceleratorPedalInput, m_brakePedalInput, m_steeringWheelInput;
        hkBool m_handbrakeOn, m_tryingToReverse;
    };
};
class hknpVehicleDefaultAnalogDriverInput : public hknpVehicleDriverInput {
    float m_slopeChangePointX, m_initialSlope, m_deadZone;
    hkBool m_autoReverse;
public:
    virtual hkBool calcTryingToReverse(float, const hknpVehicleInstance *,
                    const hknpVehicleDriverInputAnalogStatus *, FilteredDriverInputOutput &);
};
// src: PC_PDB_2019 0x141f95cd0
hkBool hknpVehicleDefaultAnalogDriverInput::calcTryingToReverse(float deltaTime,
        const hknpVehicleInstance *vehicle, const hknpVehicleDriverInputAnalogStatus *deviceStatus,
        FilteredDriverInputOutput &FilteredDriverInputOutputOut) {
    if (!m_autoReverse) return deviceStatus->m_reverseButtonPressed;
    hknpMotionId motion = vehicle->m_world->getBody(vehicle->m_bodyId).m_motionId;
    hkVector4f velocity = vehicle->m_world->getMotion(motion).m_linearVelocity;
    hkSimdFloat32 speed = velocity.length<3>();
    bool reversing = vehicle->m_isReversing;
    bool slow = speed.isLess(hkSimdFloat32::fromFloat(5.0f / 3.6f));
    bool reverseInput = !(deviceStatus->m_positionY <= 0.1f);
    if (reverseInput && speed.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        hkVector4f forward = vehicle->m_data->m_chassisOrientation.getColumn<1>();
        hkTransformf chassis_trans;
        const hkTransformf &body = vehicle->m_world->getBody(vehicle->m_bodyId).m_transform;
        hkString::memCpy16NonEmpty(&chassis_trans, &body, sizeof(hkTransformf)/16);
        forward._setRotatedDir(chassis_trans.getRotation(), forward);
        velocity.normalize<3>();
        forward.normalize<3>();
        if (forward.dot<3>(velocity).isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) return true;
    }
    if (reversing) {
        if (slow) return reverseInput;
        return true;
    }
    if (slow && reverseInput) return true;
    return false;
}
}   // namespace f4m_141f95cd0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
