// src/f4staging/f4blk_142530000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>

// @f4 0x14253ccd0
namespace f4m_14253ccd0 {
extern void* DAT_143033728[];
extern void* DAT_1430337a0[];
void FUN_1424e6cc0(void* apThis);

void** FUN_14253ccd0(void** apThis)
{
	FUN_1424e6cc0(apThis);
	apThis[0] = DAT_143033728;
	apThis[3] = DAT_1430337a0;
	return apThis;
}
}   // namespace f4m_14253ccd0

// @f4 0x14253cd10
namespace f4m_14253cd10 {
// IMovementPlannerAgent subobject of MovementPlannerAgent: only its vtable is touched here
struct MovementPlannerAgent_IMovementPlannerAgent {
    const void* const* vtable;
};

// MovementPlannerAgent: a MovementAgent (vtable at +0) implementing IMovementPlannerAgent (vtable at +0x18).  src: RTTI
struct MovementPlannerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementPlannerAgent_IMovementPlannerAgent iface;
};

// vtables of MovementPlannerAgent and of its IMovementPlannerAgent subobject (src: RTTI)
extern const void* const DAT_143033728[];
extern const void* const DAT_1430337a0[];
// IMovementPlannerAgent subobject destructor
void FUN_1424ef0f0(MovementPlannerAgent_IMovementPlannerAgent* iface);
// MovementAgent base destructor
void FUN_1424e6d00(MovementPlannerAgent* agent);

// src: RTTI: destructor of MovementPlannerAgent
void DestroyMovementPlannerAgent(MovementPlannerAgent* agent)
{
    agent->vtable = DAT_143033728;
    agent->iface.vtable = DAT_1430337a0;
    FUN_1424ef0f0(&agent->iface);
    FUN_1424e6d00(agent);
}
}   // namespace f4m_14253cd10

// @f4 0x14253cd50
namespace f4m_14253cd50 {
extern "C" {
    extern const void* DAT_146594c50;
}

struct TargetObject
{
    uint8_t unk00[0x18];
};

extern "C" void* FUN_14253cd50(TargetObject* self, void* ptr)
{
    if (*(void**)ptr == DAT_146594c50)
    {
        if (self != nullptr)
        {
            return (void*)((uint8_t*)self + 0x18);
        }
    }
    return nullptr;
}
}   // namespace f4m_14253cd50

// @f4 0x14253cd70
namespace f4m_14253cd70 {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void FUN_14253cd70(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace f4m_14253cd70

// @f4 0x14253cd90
namespace f4m_14253cd90 {
// Default position (three consecutive floats).
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

struct Slot_14253cd90
{
    uint32_t count;     // 0x00
    char pad04[0xc];
};

struct Node_14253cd90
{
    Node_14253cd90* FUN_14253cd90(void* first, void* second);

    uint32_t flags;             // 0x00
    char pad04[0xc];
    NiPoint3 position;          // 0x10
    char pad1c[4];
    Slot_14253cd90 slots[2];    // 0x20
    uint32_t count;             // 0x40
    char pad44[4];
    void* list;                 // 0x48
    void* first;                // 0x50
    void* second;               // 0x58
    void* unk60;                // 0x60
    void* unk68;                // 0x68
    uint16_t unk70;             // 0x70
    uint8_t unk72;              // 0x72
};

// Resets the node: default position, zeroed counts and pointers, then stores the two given pointers.
Node_14253cd90* Node_14253cd90::FUN_14253cd90(void* firstValue, void* secondValue)
{
    flags = 0;
    position.x = DAT_145c08da0;
    position.y = DAT_145c08da4;
    position.z = DAT_145c08da8;
    list = 0;
    for (int i = 0; i < 2; i++)
        slots[i].count = 0;
    count = 0;
    unk60 = 0;
    unk68 = 0;
    unk70 = 0;
    unk72 = 0;
    first = firstValue;
    second = secondValue;
    return this;
}
}   // namespace f4m_14253cd90

// @f4 0x14253cdf0
namespace f4m_14253cdf0 {
struct Counted_14253cdf0 {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Drops the reference the object holds at +0x48; the last reference destroys the pointee (deleting destructor).
void FUN_14253cdf0(char* object)
{
    Counted_14253cdf0* released = *reinterpret_cast<Counted_14253cdf0**>(object + 0x48);
    if (released && _InterlockedDecrement(&released->refCount) == 0) {
        released->DeletingDestructor(1);
    }
}
}   // namespace f4m_14253cdf0

// @f4 0x14253ce20
namespace f4m_14253ce20 {
namespace Movement
{
struct MaxSpeeds
{
    float fSpeed[0x1c];
};
}

// The rotation data the state fills in and the rotation-speed helper writes to.
struct RotationData
{
    uint32_t unk00;
    uint32_t unk04;
    float    fMagnitude;
    uint32_t unk0c;
    NiPoint3 eulerAngles;
    uint32_t unk1c;
};

class MovementVector
{
public:
    uint32_t unk00[4];
    float    fSpeed;
    uint32_t unk14[3];
};

struct IMovementInterface
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual float unk28() const = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40(RotationData& arData) const = 0;
    virtual void unk48() = 0;
    virtual void unk50(Movement::MaxSpeeds& arMaxSpeeds) const = 0;
};

struct IMovementState : IMovementInterface
{
    float DenormalizeAcceleration(float afValue) const;
};

class IMovementParameters
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual float unk10() const = 0;
    virtual float unk18() const = 0;
    virtual float unk20() const = 0;
};

namespace MovementUtils
{
void GetMaxRotationSpeedFromSpeed(float afSpeed, Movement::MaxSpeeds const& arMaxSpeeds, NiPoint3& arRotation);
}

extern __m128 DAT_142c48f30;

namespace {
// src: PC_PDB_2019 0x14253ce20
void ComputeAccelerationDeceleration(IMovementState const& arState, IMovementParameters const& arParameters, MovementVector const& arDesiredMovementVector, float& arfOutAcceleration, float& arfOutDeceleration, float& arfOutAngleAcceleration)
{
    Movement::MaxSpeeds maxSpeeds;
    for (unsigned int i = 0; i < 0x1c; ++i) ((uint32_t*)&maxSpeeds)[i] = 0;

    RotationData rotationData;

    arState.unk50(maxSpeeds);
    float currentRotationSpeed = arState.unk28();

    float result;
    if (currentRotationSpeed > maxSpeeds.fSpeed[10])
    {
        arfOutAcceleration = arParameters.unk10() * currentRotationSpeed;
        result = arParameters.unk18() * currentRotationSpeed;
    }
    else
    {
        arfOutAcceleration = arState.DenormalizeAcceleration(arParameters.unk10());
        result = arState.DenormalizeAcceleration(arParameters.unk18());
    }
    arfOutDeceleration = result;

    MovementUtils::GetMaxRotationSpeedFromSpeed(arDesiredMovementVector.fSpeed, maxSpeeds, rotationData.eulerAngles);

    float maxRotationSpeed = rotationData.eulerAngles.z;
    arState.unk40(rotationData);

    float magnitude = _mm_cvtss_f32(_mm_and_ps(_mm_load_ss(&rotationData.fMagnitude), DAT_142c48f30));
    float angleScale = arParameters.unk20();
    arfOutAngleAcceleration = (magnitude > maxRotationSpeed) ? angleScale * magnitude : angleScale * maxRotationSpeed;
}
}
}   // namespace f4m_14253ce20

// @f4 0x14253cf60
namespace f4m_14253cf60 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(const NiPoint3& rhs) const {
        return NiPoint3(x * rhs.x, y * rhs.y, rhs.z * z);
    }
};

namespace Movement {
    struct MaxSpeeds {
        float data[28];
        MaxSpeeds() {
            for (int i = 0; i < 28; ++i) {
                data[i] = 0.0f;
            }
        }
    };
}

struct IMovementState {
    virtual ~IMovementState();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds& arOutMaxSpeeds) const;
};

class IMovementParameters {
public:
    virtual ~IMovementParameters();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void GetMaxRotationSpeedMult(NiPoint3& arOutMult) const;
};

class MovementVector {
public:
    float eulerX, eulerY, eulerZ, eulerPad;
    float fSpeed;
    float pad14, pad18, pad1C;
};

namespace MovementUtils {
    void GetMaxRotationSpeedFromSpeed(float afSpeed, const Movement::MaxSpeeds& arMaxSpeeds, NiPoint3& arOutMaxRotationSpeed);
}

void FUN_14253cf60(const IMovementState& arState, const IMovementParameters& arParameters, const MovementVector& arDesiredMovementVector, NiPoint3& arOutMaxRotationSpeed) {
    Movement::MaxSpeeds maxSpeeds;
    if (arState.GetMaxSpeeds(maxSpeeds)) {
        NiPoint3 maxRotationSpeed;
        NiPoint3 maxRequestedRotationSpeedMult;
        arParameters.GetMaxRotationSpeedMult(maxRequestedRotationSpeedMult);
        MovementUtils::GetMaxRotationSpeedFromSpeed(arDesiredMovementVector.fSpeed, maxSpeeds, maxRotationSpeed);
        arOutMaxRotationSpeed = maxRotationSpeed * maxRequestedRotationSpeedMult;
    }
}
}   // namespace f4m_14253cf60
