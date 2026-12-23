// src/f4staging/f4blk_141d90000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141d9a530
namespace f4m_141d9a530 {
extern const hkVector4f DAT_143828470;
extern float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;

struct NiPoint3A {
    float x, y, z, alignment;
};
struct MoveData {
    NiPoint3A Angle, Displacement;
    float fTime, fCurrMoveSpeed;
    bool bVisible, bDeferMove, ForceAllowZTranslation;
};
enum MOVE_RESULTS { NoMovement };
class hknpCharacterState {
public:
    enum hknpCharacterStateType { InAir = 2 };
};
class hknpCharacterContext {
public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

struct ControllerEventSourceStorage { unsigned char storage[88]; };
struct ControllerBoundStorage { unsigned char storage[48]; };
struct CharacterSurfaceStorage { unsigned char storage[48]; };
struct hkStepInfo { float m_startTime, m_endTime, m_deltaTime, m_invDeltaTime; };
struct ControllerPoint3 { float x, y, z; };

class bhkCharacterController {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void SetLinearVelocity(const hkVector4f& velocity);
    MOVE_RESULTS Move(MoveData& arData);
    void ClearHurtfulHits();
    MOVE_RESULTS MoveImmobile(MoveData& arData, bool abAllowFalling);

    unsigned char collisionObjectState[40];
    ControllerEventSourceStorage moveFinishEvents, nonSupportContactEvents, stateChangeEvents;
    hkVector4f ForwardVec;
    hkStepInfo StepInfo;
    hkVector4f OutVelocity, InitialVelocity, VelocityMod, Direction, RotCenter;
    hkVector4f PushDelta, FakeSupportStart, hkUp, hkSupportNorm;
    ControllerBoundStorage CollisionBound, BumperCollisionBound;
    ControllerPoint3 CachedLinearVelocity, RemainderDeltaWS;
    void* pOrientationCtrl;
    CharacterSurfaceStorage SurfaceInfo;
    hknpCharacterContext Context;
};

// src: PC_PDB_2019 0x141d9a530
MOVE_RESULTS bhkCharacterController::MoveImmobile(MoveData& arData, bool abAllowFalling)
{
    MOVE_RESULTS result = NoMovement;
    if (abAllowFalling && Context.getState() == hknpCharacterState::InAir) {
        arData.Displacement.x = DAT_145c08da0;
        arData.Displacement.y = DAT_145c08da4;
        arData.Displacement.z = DAT_145c08da8;
        result = Move(arData);
    } else {
        SetLinearVelocity(DAT_143828470);
        ClearHurtfulHits();
    }
    return result;
}
}   // namespace f4m_141d9a530

// @f4 0x141d9a5e0
namespace f4m_141d9a5e0 {
struct Object_141d9a5e0
{
    char pad[0x428];
    float a;    // 0x428
    float b;    // 0x42c
};

extern const float DAT_143853350;

void FUN_141d9a5e0(Object_141d9a5e0* self)
{
    self->a = DAT_143853350;
    self->b = 4.0f;
}
}   // namespace f4m_141d9a5e0

// @f4 0x141d9a610
namespace f4m_141d9a610 {
struct Listener_141d9a610 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Reset();
};

// Clears bit 2 of the flags at +0x300 and the vector at +0x1E0, then resets the listener at +0x268.
void FUN_141d9a610(char* object)
{
    *reinterpret_cast<uint32_t*>(object + 0x300) &= ~4u;
    *reinterpret_cast<__m128*>(object + 0x1E0) = _mm_setzero_ps();
    (*reinterpret_cast<Listener_141d9a610**>(object + 0x268))->Reset();
}
}   // namespace f4m_141d9a610

// @f4 0x141d9a640
namespace f4m_141d9a640 {
extern "C" uint32_t FUN_1416a60d0(void* self);
extern "C" void FUN_140dee980(void* self, void* arg);

struct Cls_141d9a640 {
    uint8_t unk00[0xe0];
    uint8_t field0e0[0x1e0];
    uint32_t field2c0;
    uint8_t unk2c4[0x40];
    uint32_t field304;
};

extern "C" void FUN_141d9a640(Cls_141d9a640* self)
{
    if (self->field304 == 0xb) {
        return;
    }
    uint32_t v = FUN_1416a60d0(&self->field0e0[0x1c0]);
    uint32_t edx = self->field304;
    self->field2c0 = edx;
    struct {
        uint32_t a;
        uint32_t b;
    } arg;
    arg.a = v;
    arg.b = edx;
    FUN_140dee980(&self->unk00[0xe0], &arg);
    self->field304 = 0xb;
}
}   // namespace f4m_141d9a640

// @f4 0x141d9a6a0
namespace f4m_141d9a6a0 {
// Partial layout of the character controller, enough for the fall timer.
struct bhkCharacterController
{
    uint8_t pad_000[0x158];
    float fDeltaTime; // hkStepInfo::m_deltaTime
    uint8_t pad_15C[0x32C - 0x15C];
    float fFallTime;

    void UpdateFalling(); // src: PDB 1.10.155
};

void bhkCharacterController::UpdateFalling() // src: PDB 1.10.155
{
    fFallTime = fDeltaTime + fFallTime;
}
}   // namespace f4m_141d9a6a0

// @f4 0x141d9a6c0
namespace f4m_141d9a6c0 {
struct FUN_141d9a6c0_Object {
    char unknown0[0x180];
    __m128 velocity;
    char unknown190[0x178];
    float time;
};

extern float DAT_142c48d60;
extern __m128 DAT_146543e50;
extern __m128 DAT_142c49380;

static inline __m128 SumOfSquares(__m128 v)
{
    __m128 sq = _mm_mul_ps(v, v);
    __m128 x = _mm_shuffle_ps(sq, sq, 0);
    __m128 y = _mm_shuffle_ps(sq, sq, 0x55);
    __m128 z = _mm_shuffle_ps(sq, sq, 0xaa);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

// Replaces the stored vector with the scaled, masked input when the input is longer and the time is positive.
void FUN_141d9a6c0(FUN_141d9a6c0_Object* object, const __m128* input, float time)
{
    if (time > 0.0f) {
        __m128 scale = _mm_set1_ps(DAT_142c48d60 / time);
        __m128 v = _mm_and_ps(_mm_mul_ps(*input, DAT_146543e50), DAT_142c49380);
        v = _mm_mul_ps(v, scale);
        if (_mm_ucomigt_ss(SumOfSquares(v), SumOfSquares(object->velocity))) {
            object->time = time;
            object->velocity = v;
        }
    }
}
}   // namespace f4m_141d9a6c0

// @f4 0x141d9a750
namespace f4m_141d9a750 {
struct FUN_141d9a750_Struct
{
    uint8_t unk000[0x160];
    __m128 unk160;
    uint8_t unk170[0x10];
    __m128 unk180;
    uint8_t unk190[0x170];
    uint32_t unk300;
    uint8_t unk304[0x4];
    float unk308;
};

extern "C" void FUN_141d9a750(FUN_141d9a750_Struct* self)
{
    float value = self->unk308;
    __m128 zero = _mm_setzero_ps();
    if (value > 0.0f) {
        if ((self->unk300 & 0x1800) != 0) {
            return;
        }
        __m128 scale = _mm_set1_ps(value);
        __m128 result = _mm_add_ps(_mm_mul_ps(scale, self->unk180), self->unk160);
        self->unk160 = result;
        return;
    }
    self->unk180 = zero;
}
}   // namespace f4m_141d9a750

// @f4 0x141d9a850
namespace f4m_141d9a850 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x390.  src: reasoned name
struct Holder {
    char unknown000[0x390];
    RefObject* object;

    void FUN_141d9a850(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_141d9a850(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141d9a850

// @f4 0x141d9a890
namespace f4m_141d9a890 {
struct Obj {
    char m_pad_0x0[0x390];
    void* m_value;
};

void* FUN_141d9a890(Obj* self) { return self->m_value; }
}   // namespace f4m_141d9a890

// @f4 0x141d9a8a0
namespace f4m_141d9a8a0 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x3a0.  src: reasoned name
struct Holder {
    char unknown000[0x3a0];
    RefObject* object;

    void FUN_141d9a8a0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_141d9a8a0(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141d9a8a0

// @f4 0x141d9a8e0
namespace f4m_141d9a8e0 {
struct Obj {
    char m_pad_0x0[0x3a0];
    void* m_value;
};

void* FUN_141d9a8e0(Obj* self) { return self->m_value; }
}   // namespace f4m_141d9a8e0

// @f4 0x141d9a8f0
namespace f4m_141d9a8f0 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x3a8.  src: reasoned name
struct Holder {
    char unknown000[0x3a8];
    RefObject* object;

    void FUN_141d9a8f0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_141d9a8f0(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141d9a8f0

// @f4 0x141d9a930
namespace f4m_141d9a930 {
struct Obj {
    char m_pad_0x0[0x3a8];
    void* m_value;
};

void* FUN_141d9a930(Obj* self) { return self->m_value; }
}   // namespace f4m_141d9a930
