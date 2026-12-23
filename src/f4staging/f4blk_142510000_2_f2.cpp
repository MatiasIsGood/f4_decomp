// src/f4staging/f4blk_142510000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142512dd0
namespace f4m_142512dd0 {
struct Point3 {
    float x, y, z;
    Point3() {}
    Point3(float x, float y, float z) : x(x), y(y), z(z) {}
    Point3(const Point3& p) : x(p.x), y(p.y), z(p.z) {}

    Point3 operator-(const Point3& p) const { return Point3(x - p.x, y - p.y, z - p.z); }
    float dot(const Point3& p) const { return x*p.x + y*p.y + z*p.z; }
};

extern Point3 DAT_1438487c0;
extern void FUN_1424c84e0(const Point3&, const Point3&, const Point3&, Point3&, float&);
extern bool FUN_1424c7680(const Point3&, const Point3&, const Point3&, const Point3&, Point3&);

bool FUN_142512dd0(void*, const Point3& start, const Point3& end, const Point3* const* vertices) {
    Point3 from(start), to(end);
    Point3 offset = to - from;
    float squared = offset.dot(offset);
    if (squared > 1.0f) {
        float length = sqrtf(squared);
        if (length > 0.000001f) {
            float inv = 1.0f / length;
            offset.x *= inv;
            offset.y *= inv;
            offset.z *= inv;
        } else {
            offset = Point3(0, 0, 0);
        }
    }
    offset.x *= 0.1f;
    offset.y *= 0.1f;
    offset.z *= 0.1f;
    from.x += offset.x;
    from.y += offset.y;
    from.z += offset.z;
    to.x -= offset.x;
    to.y -= offset.y;
    to.z -= offset.z;
    Point3 normal;
    float area;
    FUN_1424c84e0(*vertices[0], *vertices[1], *vertices[2], normal, area);
    bool clear = true;
    for (unsigned i = 0; i < 3 && clear; ++i) {
        Point3 first(*vertices[i]), second(*vertices[(i+1)%3]), hit;
        if (FUN_1424c7680(from, to, first, second, hit)) {
            float height = normal.dot(hit - *vertices[0]) / normal.dot(DAT_1438487c0);
            clear = !(height < 180.0f && height > -64.0f);
        }
    }
    return clear;
}
}   // namespace f4m_142512dd0
