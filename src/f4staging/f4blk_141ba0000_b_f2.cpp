// src/f4staging/f4blk_141ba0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141bab570
namespace f4m_141bab570 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3() {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator*(float scale) const
    {
        NiPoint3 product;
        product.x = scale * x;
        product.y = scale * y;
        product.z = scale * z;
        return product;
    }
    NiPoint3 operator+(const NiPoint3& other) const
    {
        NiPoint3 sum;
        sum.y = y + other.y;
        sum.z = z + other.z;
        sum.x = x + other.x;
        return sum;
    }
};

inline void SetPointOnAxis(NiPoint3& point, const NiPoint3& axis, float distance, const NiPoint3& origin)
{
    point.x = axis.x * distance;
    point.y = axis.y * distance;
    point.z = axis.z * distance;
    point.x += origin.x;
    point.y += origin.y;
    point.z += origin.z;
}

class NiMatrix3 {
public:
    float entry[3][4];

    void GetCol(unsigned int col, NiPoint3& point) const
    {
        point.x = entry[col][0];
        point.y = entry[col][1];
        point.z = entry[col][2];
    }
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiFrustum {
public:
    float left;
    float right;
    float top;
    float bottom;
    float nearDist;
    float farDist;
    bool ortho;
};

class NiPlane {
public:
    NiPlane(const NiPoint3& normal, const NiPoint3& point);

    NiPoint3 normal;
    float constant;
};

class NiFrustumPlanes {
public:
    void Set(const NiFrustum& frustum, const NiTransform& world);

private:
    enum Plane { kNear, kFar, kLeft, kRight, kTop, kBottom, kPlaneCount };
    NiPlane planes[kPlaneCount];
};

// src: PC_PDB_2019 0x141bab570
void NiFrustumPlanes::Set(const NiFrustum& frustum, const NiTransform& world)
{
    NiPoint3 point;
    const NiPoint3 eye = world.translate;
    NiPoint3 direction, up, right;
    world.rotate.GetCol(0, direction);
    world.rotate.GetCol(1, up);
    world.rotate.GetCol(2, right);

    SetPointOnAxis(point, direction, frustum.nearDist, eye);
    planes[kNear] = NiPlane(direction, point);
    SetPointOnAxis(point, direction, frustum.farDist, eye);
    planes[kFar] = NiPlane(-direction, point);
    if (frustum.ortho) {
        SetPointOnAxis(point, right, frustum.left, eye);
        planes[kLeft] = NiPlane(right, point);
        SetPointOnAxis(point, right, frustum.right, eye);
        planes[kRight] = NiPlane(-right, point);
        SetPointOnAxis(point, up, frustum.top, eye);
        planes[kTop] = NiPlane(-up, point);
        SetPointOnAxis(point, up, frustum.bottom, eye);
        planes[kBottom] = NiPlane(up, point);
    } else {
        NiPoint3 normal;
        float invLength = 1.0f / sqrtf(frustum.left * frustum.left + 1.0f);
        float axial = frustum.left * invLength;
        const NiPoint3 leftSide = right * invLength;
        SetPointOnAxis(normal, direction, -axial, leftSide);
        planes[kLeft] = NiPlane(normal, eye);

        invLength = 1.0f / sqrtf(frustum.right * frustum.right + 1.0f);
        axial = frustum.right * invLength;
        const NiPoint3 rightSide = right * -invLength;
        SetPointOnAxis(normal, direction, axial, rightSide);
        planes[kRight] = NiPlane(normal, eye);

        invLength = 1.0f / sqrtf(frustum.top * frustum.top + 1.0f);
        axial = frustum.top * invLength;
        const NiPoint3 topSide = up * -invLength;
        SetPointOnAxis(normal, direction, axial, topSide);
        planes[kTop] = NiPlane(normal, eye);

        invLength = 1.0f / sqrtf(frustum.bottom * frustum.bottom + 1.0f);
        axial = frustum.bottom * invLength;
        const NiPoint3 bottomSide = up * invLength;
        SetPointOnAxis(normal, direction, -axial, bottomSide);
        planes[kBottom] = NiPlane(normal, eye);
    }
}
}   // namespace f4m_141bab570
