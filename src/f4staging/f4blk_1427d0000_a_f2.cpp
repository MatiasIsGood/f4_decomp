// src/f4staging/f4blk_1427d0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include <math.h>
#include <emmintrin.h>

// @f4 0x1427dac90
namespace f4m_1427dac90 {
extern char DAT_146722150[];

// Copies the shared settings at 0x146722150 into the object, flagging it when the value at +0x10c is positive.
void FUN_1427dac90(char* object)
{
    memcpy_s(object + 0x80, 0xb0, DAT_146722150, 0xb0);
    if (*reinterpret_cast<float*>(object + 0x10c) > 0.0f) {
        object[0x1b6] = 1;
    }
}
}   // namespace f4m_1427dac90

// @f4 0x1427dace0
namespace f4m_1427dace0 {
struct Settings_1427dace0 {
    char pad00[0x34];
    float strength;  // 34
};
struct Object_1427dace0 {
    char pad00[0x80];
    char block[0x136];  // 80
    bool active;        // 1B6
};
void FUN_14284cd30(void* block, void* a, void* b, float d);
void FUN_14284cf90(void* block, Settings_1427dace0* settings);

// Fills the block at +0x80 (FUN_14284cd30, FUN_14284cf90), flagging the object when the settings' strength is positive.
void FUN_1427dace0(Object_1427dace0* object, void* a, void* b, Settings_1427dace0* settings, float d)
{
    FUN_14284cd30(object->block, a, b, d);
    FUN_14284cf90(object->block, settings);
    if (settings->strength > 0.0f) {
        object->active = true;
    }
}
}   // namespace f4m_1427dace0

// @f4 0x1427daf70
namespace f4m_1427daf70 {
struct NiPoint2  // src: PDB 1.10.155
{
    float x;
    float y;
};

struct Camera  // src: PDB 1.10.155
{
    char pad[0xa0];
    NiPoint3 worldTranslation;
};

extern "C" Camera* DAT_146721ae0;

// ImageSpaceManager::GetDepthOfFieldParamsFromPoint  // src: PDB 1.10.155
void FUN_1427daf70(const NiPoint3* aWorldPoint, NiPoint2* aParams)
{
    Camera* camera = DAT_146721ae0;
    float dx = aWorldPoint->x - camera->worldTranslation.x;
    float dy = aWorldPoint->y - camera->worldTranslation.y;
    float dz = aWorldPoint->z - camera->worldTranslation.z;
    aParams->x = sqrt(dy * dy + dx * dx + dz * dz);
}
}   // namespace f4m_1427daf70

// @f4 0x1427dafc0
namespace f4m_1427dafc0 {
struct Vec3
{
    float x, y, z;
};

struct Camera
{
    char pad0[0xa0];
    Vec3 pos;        // +0xa0
};

extern "C" Camera *DAT_146721ae0;

// src: reasoned (distance from the camera position, written out)
float FUN_1427dafc0(Vec3 *point, float *out)
{
    Vec3 p = *point;
    Vec3 c = DAT_146721ae0->pos;

    float dy = p.y - c.y;
    float dx = p.x - c.x;
    float dz = p.z - c.z;

    float sum = dy * dy;
    sum += dx * dx;
    sum += dz * dz;

    *out = sqrtf(sum);
    return *out;
}
}   // namespace f4m_1427dafc0
