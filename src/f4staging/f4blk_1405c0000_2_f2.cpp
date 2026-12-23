// src/f4staging/f4blk_1405c0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1405c24f0
namespace f4m_1405c24f0 {
struct Point3 {
    float x, y, z;

    Point3(float a, float b, float c) : x(a), y(b), z(c) {}
    Point3(const Point3& b) : x(b.x), y(b.y), z(b.z) {}
    Point3& operator=(const Point3& b) { x = b.x; y = b.y; z = b.z; return *this; }
    Point3 operator+(const Point3& b) const {
        return Point3(x + b.x, y + b.y, z + b.z);
    }
    Point3 operator-(const Point3& b) const {
        return Point3(x - b.x, y - b.y, z - b.z);
    }
    Point3 operator*(float s) const {
        return Point3(x * s, y * s, z * s);
    }
};

extern const Point3 DAT_1438487d0;
struct PointAdjustment { float negativeY, negativeZ, positiveY, positiveZ; };
struct ShapeContext;
struct Shape;
struct ShapeIndex;
struct VertexBlend {
    const Point3** weights;
    const float* scale;
    Point3* output;
    ShapeIndex** index;
    ShapeContext* context;
};
unsigned FUN_1405a2560(ShapeContext*);
const PointAdjustment* FUN_1406064f0(ShapeIndex*, unsigned, Shape*);
float FUN_1405bfdb0(ShapeContext*, Shape*);

void FUN_1405c24f0(VertexBlend& blend, Shape* shape, const Point3* vertices) {
    Point3 center = (vertices[0] + vertices[1] + vertices[2]) * (1.0f / 3.0f);
    center = center - DAT_1438487d0;
    const Point3& weights = **blend.weights;
    Point3 point = vertices[0] * weights.x + vertices[1] * weights.y + vertices[2] * weights.z;
    ShapeContext* context = blend.context;
    *blend.output = point - center * *blend.scale;
    const PointAdjustment* adj = FUN_1406064f0(*blend.index, FUN_1405a2560(context), shape);
    if (adj) {
        float value = FUN_1405bfdb0(blend.context, shape);
        float dy = value < 0.0f ? fabsf(value) * adj->negativeY : fabsf(value) * adj->positiveY;
        float dz = value < 0.0f ? fabsf(value) * adj->negativeZ : fabsf(value) * adj->positiveZ;
        blend.output->y += dy;
        blend.output->z += dz;
    }
}
}   // namespace f4m_1405c24f0
