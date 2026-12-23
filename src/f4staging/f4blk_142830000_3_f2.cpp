// src/f4staging/f4blk_142830000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1428334b0
namespace f4m_1428334b0 {
struct Point {
    float x, y, z;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y && z == other.z;
    }
    void normalize() {
        float length = sqrtf(x * x + y * y + z * z);
        if (length > 1e-6f) {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};
struct Camera {
    char node[0x70];
    Point forward;
    char transform[0x24];
    Point position;
};
struct LightState {
    char settings[0x218];
    Point position;
};
struct ScreenPoint { float x, y, z, radius; };
struct Query { char state[16]; int index; };

extern LightState* DAT_146721b70;
extern Point DAT_145c08da0;
extern float DAT_1467230a8;
extern ScreenPoint DAT_1467230c0;
extern Query DAT_1438c9838;
extern unsigned DAT_1467230b0;
extern unsigned FUN_1428cda60(Query*);
extern bool FUN_141badab0(Camera*, const Point&, float&, float&, float&, float);

void FUN_1428334b0(Camera* camera) {
    Point light = DAT_146721b70->position;
    DAT_1467230a8 = 0.0f;
    if (light == DAT_145c08da0) {
        DAT_1467230c0.x = 0;
        DAT_1467230c0.y = 0;
        DAT_1467230c0.z = 0;
        DAT_1467230c0.radius = 0.1f;
    } else {
        Point forward;
        forward.x = camera->forward.x;
        forward.y = camera->forward.y;
        forward.z = camera->forward.z;
        Point direction = { light.x - camera->position.x, light.y - camera->position.y, light.z - camera->position.z };
        forward.normalize();
        direction.normalize();
        DAT_1467230a8 = direction.x * forward.x + direction.y * forward.y + direction.z * forward.z;
        float x, y, z;
        if (FUN_141badab0(camera, light, x, y, z, 1e-5f)) {
            if (x < 0.0f) x = 0.0f;
            else if (x > 1.0f) x = 1.0f;
            if (y < 0.0f) y = 0.0f;
            else if (y > 1.0f) y = 1.0f;
            DAT_1467230c0.x = 2.0f * x - 1.0f;
            DAT_1467230c0.y = 2.0f * y - 1.0f;
            DAT_1467230c0.z = z;
            DAT_1467230c0.radius = 0.1f;
        } else {
            DAT_1467230c0.x = 0;
            DAT_1467230c0.y = 0;
            DAT_1467230c0.z = 0;
            DAT_1467230c0.radius = 0.1f;
        }
    }
    DAT_1467230b0 = DAT_1438c9838.index >= 0 ? FUN_1428cda60(&DAT_1438c9838) : 0;
}
}   // namespace f4m_1428334b0
