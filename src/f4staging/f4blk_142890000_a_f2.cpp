// src/f4staging/f4blk_142890000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14289a0b0
namespace f4m_14289a0b0 {
struct ScreenPoint {
    float x, y;
    ScreenPoint operator+(const ScreenPoint &p) const {
        ScreenPoint v = {x + p.x, y + p.y};
        return v;
    }
    ScreenPoint operator*(const ScreenPoint &p) const {
        ScreenPoint v = {x * p.x, y * p.y};
        return v;
    }
    ScreenPoint operator-(const ScreenPoint &other) const {
        ScreenPoint d = *this;
        d.x -= other.x;
        d.y -= other.y;
        return d;
    }
};
struct WorldSphere {
    float x, y, z, radius;
};
struct ProjectionMatrix {
    float element[16];

    float projectRow(unsigned row, float x, float y, float z) const {
        const float *coefficient = element + 4 * row;
        return coefficient[0] * x + coefficient[1] * y + coefficient[2] * z + coefficient[3];
    }
};
struct Viewport {
    float left, right, top, bottom;
};
struct ProjectionCamera {
    char sceneObject[0x120];
    ProjectionMatrix transform;
    char frustumState[0x24];
    Viewport viewport;
    ProjectionMatrix getTransform() const {
        ProjectionMatrix copy;
        const float *source = transform.element;
        float *destination = copy.element;
        while (destination != copy.element + 16)
            *destination++ = *source++;
        return copy;
    }
};
extern ProjectionCamera *DAT_146733070;

void FUN_14289a0b0(const WorldSphere &sphere, ScreenPoint &result, float &screenRadius) {
    float x = sphere.x, y = sphere.y, z = sphere.z;
    bool behind = false;
    ProjectionMatrix matrix = DAT_146733070->getTransform();
    Viewport view = DAT_146733070->viewport;
    float w = matrix.projectRow(3, x, y, z);
    if (w < 0.0f)
        behind = true;
    float inverse = 1.0f / fabsf(w);
    float sx = matrix.projectRow(0, x, y, z) * inverse;
    float sy = matrix.projectRow(1, x, y, z) * inverse;
    if ((sx >= -1.0f && sx <= 1.0f && sy >= -1.0f && sy <= 1.0f) || !behind) {
        float upper = z + sphere.radius;
        float upperW = matrix.projectRow(3, x, y, upper);
        float scale = 1.0f / upperW;
        ScreenPoint center = {sx, 1.0f - sy};
        float upperX = matrix.projectRow(0, x, y, upper) * scale;
        float upperY = matrix.projectRow(1, x, y, upper) * scale;
        ScreenPoint edge = {upperX, 1.0f - upperY};
        ScreenPoint distance = center - edge;
        screenRadius = sqrtf(distance.x * distance.x + distance.y * distance.y) * 0.5f;
        if (screenRadius > 0.5f)
            screenRadius = 0.5f;
    } else {
        screenRadius = 0.3f;
    }
    ScreenPoint normalized = {sx, sy};
    ScreenPoint halfExtent = {(view.right - view.left) * 0.5f, (view.top - view.bottom) * 0.5f};
    ScreenPoint midpoint = {(view.left + view.right) * 0.5f, (view.top + view.bottom) * 0.5f};
    ScreenPoint screen = normalized * halfExtent + midpoint;
    screen.y = 1.0f - screen.y;
    if (screen.x > 1.0f)
        screen.x = 1.0f;
    else if (screen.x < 0.0f)
        screen.x = 0.0f;
    if (screen.y > 1.0f)
        screen.y = 1.0f;
    else if (screen.y < 0.0f)
        screen.y = 0.0f;
    if (behind)
        screen.x = screen.x <= 0.0f ? 0.0f : 1.0f;
    result = screen;
}
}   // namespace f4m_14289a0b0
