// src/f4staging/f4blk_141be0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141bef1d0
namespace f4m_141bef1d0 {
struct CollisionVector
{
    float x, y, z;
    CollisionVector() {}
    CollisionVector(float a, float b, float c) : x(a), y(b), z(c) {}

    CollisionVector& operator=(const CollisionVector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    CollisionVector& operator+=(const CollisionVector& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    CollisionVector& operator-=(const CollisionVector& v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    CollisionVector& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    CollisionVector operator*(float s) const
    {
        return CollisionVector(x * s, y * s, z * s);
    }

    float Dot(const CollisionVector& v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
};

struct CollisionPlane
{
    CollisionVector normal;
    float constant;
    float Distance(const CollisionVector& point) const { return normal.Dot(point) - constant; }
};

struct CollisionVolume
{
    virtual ~CollisionVolume();
};

struct CollisionHalfSpace : CollisionVolume
{
    CollisionPlane plane;
};

struct OrientedBox
{
    CollisionVector center, axis[3];
    float extent[3];
};

struct CollisionBox : CollisionVolume
{
    OrientedBox bounds;
};

bool FUN_141bef1d0(float duration, const CollisionHalfSpace& plane,
                   const CollisionVector& planeVelocity, const CollisionBox& box,
                   const CollisionVector& boxVelocity, float& contactTime,
                   CollisionVector& contact, bool calcNormals,
                   CollisionVector& planeNormal, CollisionVector& boxNormal)
{
    const CollisionPlane& surface = plane.plane;
    const OrientedBox& bounds = box.bounds;
    const CollisionVector& center = bounds.center;
    float projection[3];
    for (int i = 0; i < 3; ++i)
        projection[i] = surface.normal.Dot(bounds.axis[i]) * bounds.extent[i];
    const float radius = fabsf(projection[0]) + fabsf(projection[1]) + fabsf(projection[2]);
    const float distance = surface.Distance(center);

    if (distance >= -radius) {
        contactTime = 0.0f;
        contact = surface.normal;
        contact *= -distance;
        contact += center;
        if (calcNormals) {
            boxNormal = surface.normal;
            planeNormal = boxNormal;
            planeNormal *= -1.0f;
        }

        return true;
    }

    CollisionVector relative;
    relative = boxVelocity;
    relative -= planeVelocity;
    const float speed = surface.normal.Dot(relative);
    if (speed <= 0.0f || distance + speed * duration < -radius)
        return false;
    contactTime = (distance + radius) * (-1.0f / speed);
    contact = boxVelocity;
    contact *= contactTime;
    contact += center;

    for (int i = 0; i < 3; ++i) {
        if (fabsf(projection[i]) > 0.001f) {
            if (projection[i] > 0.0f)
                contact += bounds.axis[i] * bounds.extent[i];
            else
                contact -= bounds.axis[i] * bounds.extent[i];
        }

    }
    if (calcNormals) {
        planeNormal = surface.normal;
        planeNormal *= -1.0f;
        boxNormal = contact;
        boxNormal -= center;
    }

    return true;
}
}   // namespace f4m_141bef1d0

// @f4 0x141befda0
namespace f4m_141befda0 {
struct CollisionVector
{
    float x, y, z;
    CollisionVector() {}
    CollisionVector(float a, float b, float c) : x(a), y(b), z(c) {}

    CollisionVector& operator=(const CollisionVector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    CollisionVector& operator+=(const CollisionVector& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    CollisionVector& operator-=(const CollisionVector& v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    CollisionVector& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    CollisionVector operator*(float s) const
    {
        CollisionVector scaled;
        scaled = *this;
        scaled *= s;
        return scaled;
    }

    float Dot(const CollisionVector& v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
};

struct CollisionPlane
{
    CollisionVector normal;
    float constant;
    float Distance(const CollisionVector& point) const { return normal.Dot(point) - constant; }
};

struct CollisionVolume
{
    virtual ~CollisionVolume();
};

struct CollisionHalfSpace : CollisionVolume
{
    CollisionPlane plane;
};

// src: reasoned from the moving half-space intersection and contact equations
bool FindHalfSpaceHalfSpaceContact(float duration, const CollisionHalfSpace& first,
                                   const CollisionVector& firstVelocity, const CollisionHalfSpace& second,
                                   const CollisionVector& secondVelocity, float& contactTime,
                                   CollisionVector& contact, bool calcNormals,
                                   CollisionVector& firstNormal, CollisionVector& secondNormal)
{
    const CollisionPlane& a = first.plane;
    const CollisionPlane& b = second.plane;
    float dot = a.normal.Dot(b.normal);
    if (dot > -0.999999f) {
        float inverse = 1.0f / (1.0f - dot * dot);
        float weightA = (a.constant - dot * b.constant) * inverse;
        float weightB = (b.constant - dot * a.constant) * inverse;
        contactTime = 0.0f;
        contact = a.normal;
        contact *= weightA;
        contact += b.normal * weightB;
        if (calcNormals) {
            firstNormal = a.normal;
            firstNormal *= -1.0f;
            secondNormal = b.normal;
            secondNormal *= -1.0f;
        }
        return true;
    }
    if (a.constant <= -b.constant) {
        contactTime = 0.0f;
        float separation = a.constant - b.constant;
        contact = a.normal;
        contact *= separation;
        if (calcNormals) {
            secondNormal = a.normal;
            firstNormal = b.normal;
        }
        return true;
    }
    CollisionVector relative;
    relative = secondVelocity;
    relative -= firstVelocity;
    float speed = a.normal.Dot(relative);
    if (speed <= 0.0f || a.constant > duration * speed - b.constant)
        return false;
    contactTime = (a.constant + b.constant) / speed;
    contact = firstVelocity;
    contact *= contactTime;
    contact += a.normal * a.constant;
    if (calcNormals) {
        secondNormal = a.normal;
        firstNormal = b.normal;
    }
    return true;
}
}   // namespace f4m_141befda0
