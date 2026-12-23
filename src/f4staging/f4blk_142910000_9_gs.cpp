// src/f4staging/f4blk_142910000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x142919750
namespace f4m_142919750 {
namespace Umbra {
class Vector3 {
public:
    float x, y, z;
    Vector3() : x(0), y(0), z(0) {}
    explicit Vector3(float v) : x(v), y(v), z(v) {}
    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}
};

class Vector4 {
public:
    float x, y, z, w;
};

class Matrix4x4 {
public:
    float rows[4][4];
    Vector3 transform(const Vector3& v) const {
        return Vector3(v.x * rows[0][0] + v.y * rows[0][1] + v.z * rows[0][2] + rows[0][3],
                       v.x * rows[1][0] + v.y * rows[1][1] + v.z * rows[1][2] + rows[1][3],
                       v.x * rows[2][0] + v.y * rows[2][1] + v.z * rows[2][2] + rows[2][3]);
    }
};

static inline const float& smaller(const float& a, const float& b) {
    return a <= b ? a : b;
}
static inline const float& larger(const float& a, const float& b) {
    return a >= b ? a : b;
}

static inline Vector3 minVec(const Vector3& a, const Vector3& b) {
    return Vector3(smaller(a.x, b.x), smaller(a.y, b.y), smaller(a.z, b.z));
}
static inline Vector3 maxVec(const Vector3& a, const Vector3& b) {
    return Vector3(larger(a.x, b.x), larger(a.y, b.y), larger(a.z, b.z));
}

class AABB {
public:
    Vector3 mn, mx;
    Vector3 corner(int index) const {
        return Vector3(index & 1 ? mx.x : mn.x, index & 2 ? mx.y : mn.y, index & 4 ? mx.z : mn.z);
    }
};

class ShadowUtils {
public:
    static void getLightSpaceAABB(AABB& result, const Matrix4x4& light, const Vector4 planes[], const AABB& bounds);
};

// The frustum vertex routine takes two arrays and has no bound member name.
extern void FUN_142919450(Vector3 corners[], const Vector4 planes[]);

// src: PDB 1.10.155 0x142919750
void ShadowUtils::getLightSpaceAABB(AABB& result, const Matrix4x4& light, const Vector4 planes[], const AABB& bounds) {
    Vector3 viewMin(FLT_MAX), viewMax(-FLT_MAX);
    Vector3 boxMin(FLT_MAX), boxMax(-FLT_MAX);
    for (int i = 0; i < 8; ++i) {
        const Vector3 p = light.transform(bounds.corner(i));
        boxMin = minVec(boxMin, p);
        boxMax = maxVec(boxMax, p);
    }
    Vector3 corners[8];
    FUN_142919450(corners, planes);
    for (int i = 0; i < 8; ++i) {
        Vector3 p = corners[i];
        p = light.transform(p);
        viewMin = minVec(viewMin, p);
        viewMax = maxVec(viewMax, p);
    }
    Vector3 lo = maxVec(viewMin, boxMin);
    Vector3 hi = minVec(viewMax, boxMax);
    result.mn = lo;
    result.mx = hi;
}
}
}   // namespace f4m_142919750
