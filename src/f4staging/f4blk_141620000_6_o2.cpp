// src/f4staging/f4blk_141620000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1416269a0
namespace f4m_1416269a0 {
extern char DAT_145b02e50;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416269a0() const;
};

const void* BGSProcedureRangeExecState::FUN_1416269a0() const
{
    return &DAT_145b02e50;
}
}   // namespace f4m_1416269a0

// @f4 0x1416269b0
namespace f4m_1416269b0 {
void FUN_140834280(void* target, void* data);

struct Block_1416269b0 {
    char unk00[0x14];
    short offset;  // 14
};

struct Holder_1416269b0 {
    Block_1416269b0* block;  // 00
};

struct Object_1416269b0 {
    char unk000[0x1f8];
    Holder_1416269b0* holder;  // 1f8
};

// src: reasoned; FUN_140834280 on the target with the block data at its +0x14 offset; returns true. Name unknown.
bool FUN_1416269b0(const Object_1416269b0* object, void* target)
{
    Block_1416269b0* block = object->holder->block;
    FUN_140834280(target, (char*)block + block->offset);
    return true;
}
}   // namespace f4m_1416269b0

// @f4 0x141626a00
namespace f4m_141626a00 {
void FUN_14162e9b0();

void FUN_141626a00(void)
{
    FUN_14162e9b0();
    return;
}
}   // namespace f4m_141626a00

// @f4 0x141626a10
namespace f4m_141626a10 {
void FUN_14162e8c0();

void FUN_141626a10(void)
{
    FUN_14162e8c0();
    return;
}
}   // namespace f4m_141626a10

// @f4 0x141626a20
namespace f4m_141626a20 {
void FUN_14162e7e0();

void FUN_141626a20(void)
{
    FUN_14162e7e0();
    return;
}
}   // namespace f4m_141626a20

// @f4 0x141626a30
namespace f4m_141626a30 {
struct Vector4
{
    Vector4(const NiPoint3& point) : x(point.x), y(point.y), z(point.z), w(0.0f) {}

    float x;
    float y;
    float z;
    float w;
};

struct VectorTarget;
void FUN_14162e6f0(VectorTarget* target, void* key, const Vector4& value);

// Forwards a point as a four-component vector with w = 0.
void FUN_141626a30(VectorTarget* target, void* key, const NiPoint3& point)
{
    FUN_14162e6f0(target, key, Vector4(point));
}
}   // namespace f4m_141626a30

// @f4 0x141626a80
namespace f4m_141626a80 {
struct PhysicsPose;
struct BoneName;

struct ScalarFirstQuaternion
{
    float w, x, y, z;
};

struct __declspec(align(16)) PhysicsQuaternion
{
    float x, y, z, w;
};

bool FUN_14162e610(PhysicsPose* pose, const BoneName& bone,
                  const PhysicsQuaternion& rotation);

bool FUN_141626a80(PhysicsPose* pose, const BoneName& bone,
                  const ScalarFirstQuaternion& rotation)
{
    PhysicsQuaternion converted;
    converted.x = rotation.x;
    converted.y = rotation.y;
    converted.z = rotation.z;
    converted.w = rotation.w;
    return FUN_14162e610(pose, bone, converted);
}
}   // namespace f4m_141626a80

// @f4 0x141626af0
namespace f4m_141626af0 {
void FUN_14162b6e0();

void FUN_141626af0(void)
{
    FUN_14162b6e0();
    return;
}
}   // namespace f4m_141626af0

// @f4 0x141626b00
namespace f4m_141626b00 {
void FUN_14162b600();

void FUN_141626b00(void)
{
    FUN_14162b600();
    return;
}
}   // namespace f4m_141626b00

// @f4 0x141626b10
namespace f4m_141626b10 {
void FUN_14162b520();

void FUN_141626b10(void)
{
    FUN_14162b520();
    return;
}
}   // namespace f4m_141626b10

// @f4 0x141626b20
namespace f4m_141626b20 {
__declspec(align(16)) struct hkVector4
{
    __m128 quad;
};

// Lane masks selecting x, y and z.
extern const hkVector4 DAT_142dbeb30;
extern const hkVector4 DAT_142dbeb40;
extern const hkVector4 DAT_142dbeb60;

// Picks the lane selected by mask and returns it as a scalar.
inline float SelectLane(const __m128& value, const hkVector4& mask)
{
    __m128 masked = _mm_and_ps(mask.quad, value);
    __m128 pair = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
    __m128 lane = _mm_or_ps(_mm_shuffle_ps(pair, pair, 0xb1), pair);
    return _mm_cvtss_f32(lane);
}

struct CharacterProxy
{
    bool FUN_14162b420(void* key, hkVector4& position);
    bool FUN_141626b20(void* key, NiPoint3& position);
};

bool CharacterProxy::FUN_141626b20(void* key, NiPoint3& position)
{
    hkVector4 value;
    bool found = FUN_14162b420(key, value);
    if (found)
    {
        position.x = SelectLane(value.quad, DAT_142dbeb30);
        position.y = SelectLane(value.quad, DAT_142dbeb40);
        position.z = SelectLane(value.quad, DAT_142dbeb60);
    }
    return found;
}
}   // namespace f4m_141626b20

// @f4 0x141626bb0
namespace f4m_141626bb0 {
extern "C" bool FUN_14162b330(void* self, void* a2, void* out);

extern "C" void FUN_141626bb0(void* self, void* a2, float* out)
{
    float tmp[4];
    if (FUN_14162b330(self, a2, tmp)) {
        out[1] = tmp[0];
        out[2] = tmp[1];
        out[3] = tmp[2];
        out[0] = tmp[3];
    }
}
}   // namespace f4m_141626bb0

// @f4 0x141626c10
namespace f4m_141626c10 {
void FUN_14162b330();

void FUN_141626c10(void)
{
    FUN_14162b330();
    return;
}
}   // namespace f4m_141626c10

// @f4 0x141626c20
namespace f4m_141626c20 {
struct Obj {
    char m_pad_0x0[0x210];
    void* m_value;
};

bool FUN_141626c20(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_141626c20

// @f4 0x141626c40
namespace f4m_141626c40 {
struct AnimationGraphFlag_141626c40 {
    uint8_t value;

    AnimationGraphFlag_141626c40(uint8_t value) : value(value) {}
    bool IsSet() const { return value != 0; }
};

struct AnimationGraphState_141626c40 {
    char unknown[0x1e];
    AnimationGraphFlag_141626c40 flag;
};

struct BShkbAnimationGraph {
    char unknown[0x208];
    const AnimationGraphState_141626c40* state;

    bool FUN_141626c40() const;
};

bool BShkbAnimationGraph::FUN_141626c40() const
{
    const AnimationGraphFlag_141626c40 flag = state
        ? state->flag : AnimationGraphFlag_141626c40(0);
    return flag.IsSet();
}
}   // namespace f4m_141626c40
