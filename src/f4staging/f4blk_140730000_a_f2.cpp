// src/f4staging/f4blk_140730000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14073aa90
namespace f4m_14073aa90 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 cross(const NiPoint3 &p) const {
        return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
    }
    void unitize() {
        float square = y * y;
        square += x * x;
        square += z * z;
        float length = sqrtf(square);
        if (length > 1e-6f) {
            float scale = 1.0f / length;
            x *= scale;
            y *= scale;
            z *= scale;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};

struct __declspec(align(16)) NiMatrix3 {
    float entry[3][4];
    NiPoint3 rotate(const NiPoint3 &p) const {
        return NiPoint3(entry[1][0] * p.y + entry[0][0] * p.x + entry[2][0] * p.z,
                        entry[1][1] * p.y + entry[0][1] * p.x + entry[2][1] * p.z,
                        entry[1][2] * p.y + entry[0][2] * p.x + entry[2][2] * p.z);
    }
};

extern const NiPoint3 DAT_1438487c0, DAT_145c08da0;
struct Terrain;
extern Terrain* DAT_145aa4288;
bool FUN_1400fa0a0(Terrain*, const NiPoint3&, NiPoint3&, NiPoint3&);
struct SceneObject {
    char transformData[160];
    NiPoint3 position;
};
struct Alignment {
    NiMatrix3 rotation;
    SceneObject* object;
};
void FUN_14027f2b0(NiMatrix3*, float, float, float, float);

void FUN_14073aa90(Alignment* alignment, const NiMatrix3& basis) {
    NiPoint3 surface, normal;
    FUN_1400fa0a0(DAT_145aa4288, alignment->object->position, surface, normal);
    NiPoint3 direction = basis.rotate(normal);
    NiPoint3 axis = direction.cross(DAT_1438487c0);
    axis.unitize();
    if (axis.x != DAT_145c08da0.x || axis.y != DAT_145c08da0.y || axis.z != DAT_145c08da0.z) {
        float dot = direction.x * DAT_1438487c0.x;
        dot += direction.y * DAT_1438487c0.y;
        dot += direction.z * DAT_1438487c0.z;
        float angle = dot > -1.0f ? (dot < 1.0f ? acosf(dot) : 0.0f) : 3.14159274f;
        FUN_14027f2b0(&alignment->rotation, angle, axis.x, axis.y, axis.z);
    }
}
}   // namespace f4m_14073aa90
