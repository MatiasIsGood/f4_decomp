// src/f4staging/f4blk_141be0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141be2060
namespace f4m_141be2060 {
struct NiPoint3
{
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    void SetCross(const NiPoint3& a, const NiPoint3& b)
    {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
    }

    float Dot(const NiPoint3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }
};

bool FUN_141be2060(const NiPoint3& origin, const NiPoint3& direction,
                   const NiPoint3& v0, const NiPoint3& v1, const NiPoint3& v2,
                   bool frontOnly, NiPoint3& hit, float& distance, float& u, float& v)
{
    NiPoint3 edge1, edge2, p, offset, q;
    edge1 = v1;
    edge1 -= v0;
    edge2 = v2;
    edge2 -= v0;
    p.SetCross(direction, edge2);
    const float det = edge1.Dot(p);

    if (det >= 1.0e-5f) {
        offset = origin;
        offset -= v0;
        u = offset.Dot(p);
        if (u < 0.0f || u > det)
            return false;
        q.SetCross(offset, edge1);
        v = direction.Dot(q);
        if (v < 0.0f || u + v > det)
            return false;
        distance = edge2.Dot(q);
        if (distance < 0.0f)
            return false;
    } else if (det <= -1.0e-5f && !frontOnly) {
        offset = origin;
        offset -= v0;
        u = offset.Dot(p);
        if (u > 0.0f || u < det)
            return false;
        q.SetCross(offset, edge1);
        v = direction.Dot(q);
        if (v > 0.0f || u + v < det)
            return false;
        distance = edge2.Dot(q);
        if (distance > 0.0f)
            return false;
    } else {
        return false;
    }

    const float invDet = 1.0f / det;
    u *= invDet;
    v *= invDet;
    distance *= invDet;
    hit = direction;
    const float scale = distance;
    hit.x *= scale;
    hit.y *= scale;
    hit.z *= scale;
    hit.x += origin.x;
    hit.y += origin.y;
    hit.z += origin.z;
    return true;
}
}   // namespace f4m_141be2060

// @f4 0x141be2b10
namespace f4m_141be2b10 {
struct Vector3 {
    float x;
    float y;
    float z;
};

// A box with a center, three unit axes and the half extent along each axis.
struct OrientedBox {
    Vector3 center;   // 00
    Vector3 axes[3];  // 0C
    float extents[3]; // 30
};

struct BoxShape {
    void* unk00;      // 00
    OrientedBox box;  // 08
};

struct Sphere {
    Vector3 center;  // 00
    float radius;    // 0C
};

struct SphereShape {
    void* unk00;    // 00
    Sphere sphere;  // 08
};

// A segment from origin to origin + direction.
struct Segment {
    Vector3 origin;
    Vector3 direction;
};

// The zero vector.
extern Vector3 DAT_145c08da0;

// Squared distance from a point to a box; also returns the closest point's box coordinates.
float FUN_141bfc9c0(const Vector3* point, const OrientedBox* box, float* boxU, float* boxV, float* boxW);
// Squared distance from a segment to a box; also returns the segment parameter and the box coordinates.
float FUN_141bfcb10(const Segment* segment, const OrientedBox* box, float* segmentT, float* boxU, float* boxV,
                    float* boxW);

// Tests a sphere against a box: true when the sphere's center lies inside the box, or when the sphere, moved by
// fraction of the motion from start to end, passes within its radius of the box.
bool FUN_141be2b10(float fraction, BoxShape* boxShape, const Vector3* start, SphereShape* sphereShape,
                   const Vector3* end)
{
    float centerX = sphereShape->sphere.center.x;
    float centerY = sphereShape->sphere.center.y;
    float centerZ = sphereShape->sphere.center.z;
    float dx = centerX - boxShape->box.center.x;
    float dy = centerY - boxShape->box.center.y;
    float dz = centerZ - boxShape->box.center.z;
    // Inside when the offset from the box center projects within the half extent on every axis.
    const OrientedBox* box = &boxShape->box;
    if (fabsf(dx * box->axes[0].x + dy * box->axes[0].y + dz * box->axes[0].z) <= box->extents[0] &&
        fabsf(dx * box->axes[1].x + dy * box->axes[1].y + dz * box->axes[1].z) <= box->extents[1] &&
        fabsf(dx * box->axes[2].x + dy * box->axes[2].y + dz * box->axes[2].z) <= box->extents[2]) {
        return true;
    }

    // Otherwise compare the squared distance from the box to the center (when not moving) or to the swept segment.
    float boxU;
    float boxV;
    float boxW;
    float distanceSquared;
    float motionX = end->x - start->x;
    float motionY = end->y - start->y;
    float motionZ = end->z - start->z;
    if (motionX == DAT_145c08da0.x && motionY == DAT_145c08da0.y && motionZ == DAT_145c08da0.z) {
        distanceSquared = FUN_141bfc9c0(&sphereShape->sphere.center, box, &boxU, &boxV, &boxW);
    } else {
        Segment segment;
        segment.origin.x = centerX;
        segment.origin.y = centerY;
        segment.origin.z = centerZ;
        segment.direction.x = motionX * fraction;
        segment.direction.y = motionY * fraction;
        segment.direction.z = motionZ * fraction;
        float segmentT;
        distanceSquared = FUN_141bfcb10(&segment, box, &segmentT, &boxU, &boxV, &boxW);
    }
    float radius = sphereShape->sphere.radius;
    return radius * radius >= distanceSquared;
}
}   // namespace f4m_141be2b10

// @f4 0x141be2d00
namespace f4m_141be2d00 {
// src: PDB 1.10.155 (function name, parameter name)
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// src: PDB 1.10.155 (members, copy constructor, assignment, compound operators, Dot, Cross)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }

    NiPoint3 Cross(const NiPoint3& other) const
    {
        return NiPoint3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
};

// src: PDB 1.10.155 (members)
class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

// src: PDB 1.10.155 (slot 2 is the destructor; the other slots are not used here)
class NiBoundingVolume
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual ~NiBoundingVolume();
};

// src: PC_PDB_2019 0x141be2d00 (class and function names)
// src: PDB 1.10.155 (base, member, accessors, parameter names)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiPoint3& GetCenter() const { return m_kBox.m_kCenter; }
    const NiPoint3* GetAxes() const { return m_kBox.m_akAxis; }
    const float* GetExtents() const { return m_kBox.m_afExtent; }

    static bool BoxBoxTestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
        const NiBoundingVolume& kBV1, const NiPoint3& kV1);

    NiBox m_kBox;
};

// Do two oriented boxes touch at any time from now to fTime, each moving with its own velocity? False as soon as
// one axis separates them over the whole time, true when none does.
bool NiBoxBV::BoxBoxTestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
    const NiBoundingVolume& kBV1, const NiPoint3& kV1)
{
    const NiBoxBV& box0 = static_cast<const NiBoxBV&>(kBV0);
    const NiBoxBV& box1 = static_cast<const NiBoxBV&>(kBV1);

    const NiPoint3* axes0 = box0.GetAxes();
    const NiPoint3* axes1 = box1.GetAxes();
    const float* extent0 = box0.GetExtents();
    const float* extent1 = box1.GetExtents();

    NiPoint3 relativeVelocity;      // of the second box, seen from the first
    NiPoint3 startOffset;           // from the first centre to the second, now
    NiPoint3 endOffset;             // the same at fTime
    float axisDot[3][3];            // each axis of the first box with each axis of the second
    float absAxisDot[3][3];
    float startAlong[3];            // the start offset along each axis of the first box
    float endAlong[3];              // the end offset along each axis of the first box
    float radius0;
    float radius1;
    float distance;
    float reach;

    relativeVelocity = kV1;
    relativeVelocity -= kV0;
    startOffset = box1.GetCenter();
    startOffset -= box0.GetCenter();
    endOffset = relativeVelocity;
    endOffset *= fTime;
    endOffset += startOffset;

    // The first box's first axis.
    axisDot[0][0] = axes0[0].Dot(axes1[0]);
    axisDot[0][1] = axes0[0].Dot(axes1[1]);
    axisDot[0][2] = axes0[0].Dot(axes1[2]);
    startAlong[0] = axes0[0].Dot(startOffset);
    endAlong[0] = axes0[0].Dot(endOffset);
    absAxisDot[0][0] = NiAbs(axisDot[0][0]);
    absAxisDot[0][1] = NiAbs(axisDot[0][1]);
    absAxisDot[0][2] = NiAbs(axisDot[0][2]);
    radius1 = (extent1[0] * absAxisDot[0][0]) + (extent1[1] * absAxisDot[0][1]) + (extent1[2] * absAxisDot[0][2]);
    reach = extent0[0] + radius1;
    if (startAlong[0] > reach)
    {
        if (endAlong[0] > reach)
            return false;
    }
    else if (startAlong[0] < -reach)
    {
        if (endAlong[0] < -reach)
            return false;
    }

    // The first box's second axis.
    axisDot[1][0] = axes0[1].Dot(axes1[0]);
    axisDot[1][1] = axes0[1].Dot(axes1[1]);
    axisDot[1][2] = axes0[1].Dot(axes1[2]);
    startAlong[1] = axes0[1].Dot(startOffset);
    endAlong[1] = axes0[1].Dot(endOffset);
    absAxisDot[1][0] = NiAbs(axisDot[1][0]);
    absAxisDot[1][1] = NiAbs(axisDot[1][1]);
    absAxisDot[1][2] = NiAbs(axisDot[1][2]);
    radius1 = (extent1[0] * absAxisDot[1][0]) + (extent1[1] * absAxisDot[1][1]) + (extent1[2] * absAxisDot[1][2]);
    reach = extent0[1] + radius1;
    if (startAlong[1] > reach)
    {
        if (endAlong[1] > reach)
            return false;
    }
    else if (startAlong[1] < -reach)
    {
        if (endAlong[1] < -reach)
            return false;
    }

    // The first box's third axis.
    axisDot[2][0] = axes0[2].Dot(axes1[0]);
    axisDot[2][1] = axes0[2].Dot(axes1[1]);
    axisDot[2][2] = axes0[2].Dot(axes1[2]);
    startAlong[2] = axes0[2].Dot(startOffset);
    endAlong[2] = axes0[2].Dot(endOffset);
    absAxisDot[2][0] = NiAbs(axisDot[2][0]);
    absAxisDot[2][1] = NiAbs(axisDot[2][1]);
    absAxisDot[2][2] = NiAbs(axisDot[2][2]);
    radius1 = (extent1[0] * absAxisDot[2][0]) + (extent1[1] * absAxisDot[2][1]) + (extent1[2] * absAxisDot[2][2]);
    reach = extent0[2] + radius1;
    if (startAlong[2] > reach)
    {
        if (endAlong[2] > reach)
            return false;
    }
    else if (startAlong[2] < -reach)
    {
        if (endAlong[2] < -reach)
            return false;
    }

    // The second box's first axis. The end distance is only worked out when the start distance is outside.
    radius0 = (extent0[0] * absAxisDot[0][0]) + (extent0[1] * absAxisDot[1][0]) + (extent0[2] * absAxisDot[2][0]);
    distance = axes1[0].Dot(startOffset);
    reach = radius0 + extent1[0];
    if (distance > reach)
    {
        if (axes1[0].Dot(endOffset) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if (axes1[0].Dot(endOffset) < -reach)
            return false;
    }

    // The second box's second axis.
    radius0 = (extent0[0] * absAxisDot[0][1]) + (extent0[1] * absAxisDot[1][1]) + (extent0[2] * absAxisDot[2][1]);
    distance = axes1[1].Dot(startOffset);
    reach = radius0 + extent1[1];
    if (distance > reach)
    {
        if (axes1[1].Dot(endOffset) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if (axes1[1].Dot(endOffset) < -reach)
            return false;
    }

    // The second box's third axis.
    radius0 = (extent0[0] * absAxisDot[0][2]) + (extent0[1] * absAxisDot[1][2]) + (extent0[2] * absAxisDot[2][2]);
    distance = axes1[2].Dot(startOffset);
    reach = radius0 + extent1[2];
    if (distance > reach)
    {
        if (axes1[2].Dot(endOffset) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if (axes1[2].Dot(endOffset) < -reach)
            return false;
    }

    // The nine cross products of one axis from each box.
    // First axis of the first box with the first axis of the second.
    radius0 = (extent0[1] * absAxisDot[2][0]) + (extent0[2] * absAxisDot[1][0]);
    radius1 = (extent1[1] * absAxisDot[0][2]) + (extent1[2] * absAxisDot[0][1]);
    distance = (startAlong[2] * axisDot[1][0]) - (startAlong[1] * axisDot[2][0]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[2] * axisDot[1][0]) - (endAlong[1] * axisDot[2][0]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[2] * axisDot[1][0]) - (endAlong[1] * axisDot[2][0]) < -reach)
            return false;
    }

    // First with second.
    radius0 = (extent0[1] * absAxisDot[2][1]) + (extent0[2] * absAxisDot[1][1]);
    radius1 = (extent1[0] * absAxisDot[0][2]) + (extent1[2] * absAxisDot[0][0]);
    distance = (startAlong[2] * axisDot[1][1]) - (startAlong[1] * axisDot[2][1]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[2] * axisDot[1][1]) - (endAlong[1] * axisDot[2][1]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[2] * axisDot[1][1]) - (endAlong[1] * axisDot[2][1]) < -reach)
            return false;
    }

    // First with third.
    radius0 = (extent0[1] * absAxisDot[2][2]) + (extent0[2] * absAxisDot[1][2]);
    radius1 = (extent1[0] * absAxisDot[0][1]) + (extent1[1] * absAxisDot[0][0]);
    distance = (startAlong[2] * axisDot[1][2]) - (startAlong[1] * axisDot[2][2]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[2] * axisDot[1][2]) - (endAlong[1] * axisDot[2][2]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[2] * axisDot[1][2]) - (endAlong[1] * axisDot[2][2]) < -reach)
            return false;
    }

    // Second with first.
    radius0 = (extent0[0] * absAxisDot[2][0]) + (extent0[2] * absAxisDot[0][0]);
    radius1 = (extent1[1] * absAxisDot[1][2]) + (extent1[2] * absAxisDot[1][1]);
    distance = (startAlong[0] * axisDot[2][0]) - (startAlong[2] * axisDot[0][0]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[0] * axisDot[2][0]) - (endAlong[2] * axisDot[0][0]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[0] * axisDot[2][0]) - (endAlong[2] * axisDot[0][0]) < -reach)
            return false;
    }

    // Second with second.
    radius0 = (extent0[0] * absAxisDot[2][1]) + (extent0[2] * absAxisDot[0][1]);
    radius1 = (extent1[0] * absAxisDot[1][2]) + (extent1[2] * absAxisDot[1][0]);
    distance = (startAlong[0] * axisDot[2][1]) - (startAlong[2] * axisDot[0][1]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[0] * axisDot[2][1]) - (endAlong[2] * axisDot[0][1]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[0] * axisDot[2][1]) - (endAlong[2] * axisDot[0][1]) < -reach)
            return false;
    }

    // Second with third.
    radius0 = (extent0[0] * absAxisDot[2][2]) + (extent0[2] * absAxisDot[0][2]);
    radius1 = (extent1[0] * absAxisDot[1][1]) + (extent1[1] * absAxisDot[1][0]);
    distance = (startAlong[0] * axisDot[2][2]) - (startAlong[2] * axisDot[0][2]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[0] * axisDot[2][2]) - (endAlong[2] * axisDot[0][2]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[0] * axisDot[2][2]) - (endAlong[2] * axisDot[0][2]) < -reach)
            return false;
    }

    // Third with first.
    radius0 = (extent0[0] * absAxisDot[1][0]) + (extent0[1] * absAxisDot[0][0]);
    radius1 = (extent1[1] * absAxisDot[2][2]) + (extent1[2] * absAxisDot[2][1]);
    distance = (startAlong[1] * axisDot[0][0]) - (startAlong[0] * axisDot[1][0]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[1] * axisDot[0][0]) - (endAlong[0] * axisDot[1][0]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[1] * axisDot[0][0]) - (endAlong[0] * axisDot[1][0]) < -reach)
            return false;
    }

    // Third with second.
    radius0 = (extent0[0] * absAxisDot[1][1]) + (extent0[1] * absAxisDot[0][1]);
    radius1 = (extent1[0] * absAxisDot[2][2]) + (extent1[2] * absAxisDot[2][0]);
    distance = (startAlong[1] * axisDot[0][1]) - (startAlong[0] * axisDot[1][1]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[1] * axisDot[0][1]) - (endAlong[0] * axisDot[1][1]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[1] * axisDot[0][1]) - (endAlong[0] * axisDot[1][1]) < -reach)
            return false;
    }

    // Third with third.
    radius0 = (extent0[0] * absAxisDot[1][2]) + (extent0[1] * absAxisDot[0][2]);
    radius1 = (extent1[0] * absAxisDot[2][1]) + (extent1[1] * absAxisDot[2][0]);
    distance = (startAlong[1] * axisDot[0][2]) - (startAlong[0] * axisDot[1][2]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[1] * axisDot[0][2]) - (endAlong[0] * axisDot[1][2]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[1] * axisDot[0][2]) - (endAlong[0] * axisDot[1][2]) < -reach)
            return false;
    }

    // No fixed axis separates the boxes. Seen along the relative motion they can still pass beside each other,
    // so test the six axes made of the velocity crossed with each box axis.
    NiPoint3 velocityCrossOffset = relativeVelocity.Cross(startOffset);
    float velocityAlong0[3], velocityAlong1[3];

    // The velocity crossed with the first box's first axis.
    velocityAlong0[1] = relativeVelocity.Dot(axes0[1]);
    velocityAlong0[2] = relativeVelocity.Dot(axes0[2]);
    distance = NiAbs(axes0[0].Dot(velocityCrossOffset));
    radius0 = extent0[1] * NiAbs(velocityAlong0[2]) + extent0[2] * NiAbs(velocityAlong0[1]);
    radius1 = extent1[0] * NiAbs(axisDot[1][0] * velocityAlong0[2] - axisDot[2][0] * velocityAlong0[1]) +
        extent1[1] * NiAbs(axisDot[1][1] * velocityAlong0[2] - axisDot[2][1] * velocityAlong0[1]) +
        extent1[2] * NiAbs(axisDot[1][2] * velocityAlong0[2] - axisDot[2][2] * velocityAlong0[1]);
    reach = radius0 + radius1;
    if (distance > reach)
        return false;

    // With the first box's second axis.
    velocityAlong0[0] = relativeVelocity.Dot(axes0[0]);
    distance = NiAbs(axes0[1].Dot(velocityCrossOffset));
    radius0 = extent0[2] * NiAbs(velocityAlong0[0]) + extent0[0] * NiAbs(velocityAlong0[2]);
    radius1 = extent1[0] * NiAbs(axisDot[2][0] * velocityAlong0[0] - axisDot[0][0] * velocityAlong0[2]) +
        extent1[1] * NiAbs(axisDot[2][1] * velocityAlong0[0] - axisDot[0][1] * velocityAlong0[2]) +
        extent1[2] * NiAbs(axisDot[2][2] * velocityAlong0[0] - axisDot[0][2] * velocityAlong0[2]);
    reach = radius0 + radius1;
    if (distance > reach)
        return false;

    // With the first box's third axis.
    distance = NiAbs(axes0[2].Dot(velocityCrossOffset));
    radius0 = extent0[0] * NiAbs(velocityAlong0[1]) + extent0[1] * NiAbs(velocityAlong0[0]);
    radius1 = extent1[0] * NiAbs(axisDot[0][0] * velocityAlong0[1] - axisDot[1][0] * velocityAlong0[0]) +
        extent1[1] * NiAbs(axisDot[0][1] * velocityAlong0[1] - axisDot[1][1] * velocityAlong0[0]) +
        extent1[2] * NiAbs(axisDot[0][2] * velocityAlong0[1] - axisDot[1][2] * velocityAlong0[0]);
    reach = radius0 + radius1;
    if (distance > reach)
        return false;

    // With the second box's first axis.
    velocityAlong1[1] = relativeVelocity.Dot(axes1[1]);
    velocityAlong1[2] = relativeVelocity.Dot(axes1[2]);
    distance = NiAbs(axes1[0].Dot(velocityCrossOffset));
    radius0 = extent0[0] * NiAbs(axisDot[0][1] * velocityAlong1[2] - axisDot[0][2] * velocityAlong1[1]) +
        extent0[1] * NiAbs(axisDot[1][1] * velocityAlong1[2] - axisDot[1][2] * velocityAlong1[1]) +
        extent0[2] * NiAbs(axisDot[2][1] * velocityAlong1[2] - axisDot[2][2] * velocityAlong1[1]);
    radius1 = extent1[1] * NiAbs(velocityAlong1[2]) + extent1[2] * NiAbs(velocityAlong1[1]);
    reach = radius0 + radius1;
    if (distance > reach)
        return false;

    // With the second box's second axis.
    velocityAlong1[0] = relativeVelocity.Dot(axes1[0]);
    distance = NiAbs(axes1[1].Dot(velocityCrossOffset));
    radius0 = extent0[0] * NiAbs(axisDot[0][2] * velocityAlong1[0] - axisDot[0][0] * velocityAlong1[2]) +
        extent0[1] * NiAbs(axisDot[1][2] * velocityAlong1[0] - axisDot[1][0] * velocityAlong1[2]) +
        extent0[2] * NiAbs(axisDot[2][2] * velocityAlong1[0] - axisDot[2][0] * velocityAlong1[2]);
    radius1 = extent1[2] * NiAbs(velocityAlong1[0]) + extent1[0] * NiAbs(velocityAlong1[2]);
    reach = radius0 + radius1;
    if (distance > reach)
        return false;

    // With the second box's third axis.
    distance = NiAbs(axes1[2].Dot(velocityCrossOffset));
    radius0 = extent0[0] * NiAbs(axisDot[0][0] * velocityAlong1[1] - axisDot[0][1] * velocityAlong1[0]) +
        extent0[1] * NiAbs(axisDot[1][0] * velocityAlong1[1] - axisDot[1][1] * velocityAlong1[0]) +
        extent0[2] * NiAbs(axisDot[2][0] * velocityAlong1[1] - axisDot[2][1] * velocityAlong1[0]);
    radius1 = extent1[0] * NiAbs(velocityAlong1[1]) + extent1[1] * NiAbs(velocityAlong1[0]);
    reach = radius0 + radius1;
    if (distance > reach)
        return false;

    return true;
}
}   // namespace f4m_141be2d00
