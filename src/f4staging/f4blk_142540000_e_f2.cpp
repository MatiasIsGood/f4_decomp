// src/f4staging/f4blk_142540000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

// @f4 0x14254ec30
namespace f4m_14254ec30 {
__declspec(align(16)) struct NiPoint3A
{
    float x;
    float y;
    float z;
    float w;
};

__declspec(align(16)) struct NiMatrix3
{
    NiPoint3A row[3];
};

struct MovementStateFollowPath
{
    void* m0;
    void* m8;

    float FUN_14254ec30() const;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_1438487b0;
extern float DAT_1438487b4;
extern float DAT_1438487b8;
extern void* DAT_146594740;

void FUN_1424e9d80(float, float, float, NiMatrix3&);

float MovementStateFollowPath::FUN_14254ec30() const
{
    void* p = m8;
    if (p != 0)
    {
        void* q = (*(void* (**)(void*, void*))(*(uint64_t*)p + 0x18))(p, &DAT_146594740);
        if (q != 0)
        {
            NiPoint3A angles;
            void* p0 = *(void**)((uint8_t*)this - 8);
            (*(void (**)(void*, NiPoint3A*))(*(uint64_t*)p0 + 0x48))(p0, &angles);
            NiMatrix3 mat;
            FUN_1424e9d80(angles.z, angles.x, angles.y, mat);
            NiPoint3 vel;
            vel.x = DAT_145c08da0;
            vel.y = DAT_145c08da4;
            vel.z = DAT_145c08da8;
            float f = 0.0f;
            (*(void (**)(void*, NiPoint3*, float*))(*(uint64_t*)q + 0x18))(q, &vel, &f);
            NiPoint3A velA;
            velA.x = vel.x;
            velA.y = vel.y;
            velA.z = vel.z;
            void* p0b = *(void**)((uint8_t*)this - 8);
            float speed = (*(float (**)(void*))(*(uint64_t*)p0b + 0x28))(p0b);
            angles.x = mat.row[0].x * DAT_1438487b0 + mat.row[1].x * DAT_1438487b4 + mat.row[2].x * DAT_1438487b8;
            angles.y = mat.row[0].y * DAT_1438487b0 + mat.row[1].y * DAT_1438487b4 + mat.row[2].y * DAT_1438487b8;
            angles.z = mat.row[0].z * DAT_1438487b0 + mat.row[1].z * DAT_1438487b4 + mat.row[2].z * DAT_1438487b8;
            __m128 m0 = _mm_load_ps(&angles.x);
            __m128 ms = _mm_set1_ps(speed);
            __m128 mv = _mm_load_ps(&velA.x);
            __m128 diff = _mm_sub_ps(_mm_mul_ps(m0, ms), mv);
            NiPoint3A d;
            _mm_store_ps(&d.x, diff);
            return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        }
    }
    void* p0 = *(void**)((uint8_t*)this - 8);
    return (*(float (**)(void*))(*(uint64_t*)p0 + 0x28))(p0);
}
}   // namespace f4m_14254ec30
