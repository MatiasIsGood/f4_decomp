// src/f4staging/f4blk_140ad0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x140adb820
namespace f4m_140adb820 {
// The game's point type: the HUD keeps the three components in a four-wide
// aligned vector so the difference of two positions is one vector subtract.
struct NiPoint3 {
    float x;
    float y;
    float z;

    float GetUnclampedZAngleFromVector() const;   // 0x141b8f7d0
};

struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
    float w;
};

struct RefCountBase {
    void** vtable;                 // +0
    volatile long refCount;        // +8
};

struct Actor {
    uint8_t padding0[0x20];
    RefCountBase refBase;          // +0x20
    uint8_t padding30[0xd0 - 0x30];
    NiPoint3A position;            // +0xd0
};

struct PlayerCamera {
    uint8_t padding0[0x194];
    float yaw;                     // +0x194
};

struct Player {
    uint8_t padding0[0xd0];
    NiPoint3A position;            // +0xd0
};

inline __m128 positionDifference(const NiPoint3A* a, const NiPoint3A* b)
{
    return _mm_sub_ps(_mm_load_ps(reinterpret_cast<const float*>(a)),
                      _mm_load_ps(reinterpret_cast<const float*>(b)));
}

struct CachedTarget {
    Actor* actor;                  // +0
    bool resolved;                 // +8
    uint8_t padding9[7];
    void* source;                  // +0x10
};

// The target-health model's cached-target evaluator.  src: PC_PDB_2019
struct lambda_0369d9403e711b80996fe54eab096c63 {
    void* model;                   // +0
    CachedTarget* cached;          // +8

    int operator()() const;
};

extern PlayerCamera* DAT_1458ceb28;
extern Player* volatile DAT_145aa4388;
extern const float DAT_14377c504;
extern const float DAT_142c48d60;

extern Actor* FUN_140154ea0(void* reference);
extern void** FUN_140adec60(void* source);
float GetAngleDelta(float cameraYaw, float targetAngle);

// src: PC_PDB_2019 0x140adb820
int lambda_0369d9403e711b80996fe54eab096c63::operator()() const
{
    CachedTarget* cached = this->cached;
    if (!cached->resolved)
    {
        cached->actor = FUN_140154ea0(*FUN_140adec60(cached->source));
        if (!cached->resolved)
            cached->resolved = true;
    }

    Actor* actor = cached->actor;
    if (actor)
        _InterlockedIncrement(&actor->refBase.refCount);

    float angle = 0.0f;
    __m128 diff = positionDifference(&actor->position, &DAT_145aa4388->position);
    NiPoint3A delta;
    _mm_store_ps(reinterpret_cast<float*>(&delta), diff);
    NiPoint3 direction;
    direction.x = _mm_cvtss_f32(diff);
    direction.y = _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0x55));
    direction.z = _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0xaa));
    if (direction.x != 0.0f || direction.y != 0.0f)
    {
        angle = direction.GetUnclampedZAngleFromVector();
        angle = GetAngleDelta(DAT_1458ceb28->yaw, angle);
    }

    float degrees = angle * DAT_14377c504;
    float rounded = static_cast<float>(static_cast<int>(degrees));
    if (rounded - degrees < 0.0f)
        rounded = rounded + DAT_142c48d60;
    int heading = static_cast<int>(rounded);
    (void)delta;

    if (actor)
    {
        RefCountBase* refBase = &actor->refBase;
        const long count = _InterlockedDecrement(&refBase->refCount);
        if ((count & 0x3ff) == 0)
        {
            typedef void (__fastcall *DestroyFn)(RefCountBase*);
            reinterpret_cast<DestroyFn>(refBase->vtable[1])(refBase);
        }
    }
    return heading;
}
}   // namespace f4m_140adb820
