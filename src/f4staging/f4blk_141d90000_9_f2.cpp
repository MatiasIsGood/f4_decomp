// src/f4staging/f4blk_141d90000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141d99310
namespace f4m_141d99310 {
// src: reasoned - clamps a sensor range against a bounds component.


struct Vtbl;

struct Obj
{
    Vtbl* m_vtbl;
    char m_pad[0x328 - 8];
    float m_range;
};

struct Vtbl
{
    void* m_unused[0x33];
    void (*m_getBounds)(Obj* self, __m128* out, bool flag);
};

extern "C" __declspec(align(16)) const float DAT_142e42610[4];
extern "C" const float DAT_1438532c8;

float FUN_141d99310(Obj* self)
{
    if (0.0f == self->m_range)
        return 0.0f;

    __m128 bounds;
    self->m_vtbl->m_getBounds(self, &bounds, true);

    __m128 v = _mm_and_ps(_mm_load_ps(DAT_142e42610), bounds);
    v = _mm_or_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 0, 3, 2)), v);
    v = _mm_or_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 3, 0, 1)), v);

    float result = self->m_range - _mm_cvtss_f32(v) * DAT_1438532c8;

    if (result > 0.0f)
        return result;

    return 0.0f;
}
}   // namespace f4m_141d99310

// @f4 0x141d997a0
namespace f4m_141d997a0 {
// The world bounding sphere of a scene graph object.
struct NiBound
{
    NiPoint3 center;
    float radius;
};

class NiAVObject
{
public:
    char m_pad[0xb0];
    NiBound worldBound;  // +0xb0
};

// Holds the distance from a point to the edge of an object's bound.
class BoundDistanceTracker
{
public:
    void UpdateDistance(const NiPoint3& point, const NiAVObject* object);

    char m_pad[0x37c];
    float distanceToBound;  // +0x37c
};

// src: reasoned name. Stores how far the point lies outside the object's world bound (0 when inside).
void BoundDistanceTracker::UpdateDistance(const NiPoint3& point, const NiAVObject* object)
{
    if (object)
    {
        float dx = point.x - object->worldBound.center.x;
        float dy = point.y - object->worldBound.center.y;
        float dz = point.z - object->worldBound.center.z;
        float distance = sqrtf(dx * dx + dy * dy + dz * dz) - object->worldBound.radius;
        distanceToBound = distance > 0.0f ? distance : 0.0f;
    }
}
}   // namespace f4m_141d997a0
