// src/f4staging/f4blk_141be0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bebf90
namespace f4m_141bebf90 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        const NiPoint3 result = {x + rhs.x, y + rhs.y, z + rhs.z};
        return result;
    }

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        const NiPoint3 result = {x - rhs.x, y - rhs.y, z - rhs.z};
        return result;
    }

    NiPoint3 operator*(float scale) const
    {
        const NiPoint3 result = {x * scale, y * scale, z * scale};
        return result;
    }

    float Dot(const NiPoint3& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

extern const NiPoint3 DAT_145c08da0;

class NiBox
{
public:
    NiPoint3 center;
    NiPoint3 axes[3];
    float extents[3];
};

class NiSphere
{
public:
    NiPoint3 center;
    float radius;

    void SetCenter(const NiPoint3& point) { center = point; }
    void SetRadius(float size) { radius = size; }
};

class NiBoundingVolume
{
    const void* vtable;
};

class NiSphereBV : public NiBoundingVolume
{
public:
    NiSphereBV(float radius, const NiPoint3& center);

    NiSphere sphere;
};

class NiBoxBV : public NiBoundingVolume
{
public:
    static bool BoxSphereTestIntersect(float maxTime, const NiBoundingVolume& box,
                                       const NiPoint3& boxVelocity, const NiBoundingVolume& sphere,
                                       const NiPoint3& sphereVelocity);

protected:
    static void RefinePoint(float maxTime, const NiBoxBV* firstBox, const NiPoint3* firstVelocity,
                            const NiBoxBV* secondBox, const NiPoint3* secondVelocity,
                            float& contactTime, NiPoint3& contactPoint);

private:
    NiBox box;
};

inline float SnapToFace(float coordinate, float extent)
{
    const float threshold = 0.99f * extent;
    if (coordinate > threshold)
        coordinate = extent;
    else if (!(coordinate >= -threshold))
        coordinate = -extent;
    return coordinate;
}

// src: PC_PDB_2019 0x141bebf90
void NiBoxBV::RefinePoint(float maxTime, const NiBoxBV* firstBox, const NiPoint3* firstVelocity,
                          const NiBoxBV* secondBox, const NiPoint3* secondVelocity,
                          float& contactTime, NiPoint3& contactPoint)
{
    NiSphereBV probe(1.0f, DAT_145c08da0);
    probe.sphere.SetCenter(contactPoint);
    probe.sphere.SetRadius(0.01f);

    // Both tests use the initial contact point, even if the first box moves it.
    if (!BoxSphereTestIntersect(maxTime, *firstBox, *firstVelocity, probe, DAT_145c08da0))
    {
        const NiBox& box = firstBox->box;
        const float time = contactTime;
        const NiPoint3 point = contactPoint;
        const NiPoint3 velocity = *firstVelocity;
        const NiPoint3 center = velocity * time + box.center;
        const NiPoint3 offset = point - center;
        NiPoint3 local = {
            box.axes[0].Dot(offset), box.axes[1].Dot(offset), box.axes[2].Dot(offset)
        };

        local.x = SnapToFace(local.x, box.extents[0]);
        local.y = SnapToFace(local.y, box.extents[1]);
        local.z = SnapToFace(local.z, box.extents[2]);

        contactPoint = center;
        NiPoint3 axis = box.axes[0];
        axis *= local.x;
        contactPoint += axis;
        axis = box.axes[1];
        axis *= local.y;
        contactPoint += axis;
        axis = box.axes[2];
        axis *= local.z;
        contactPoint += axis;
    }
    if (!BoxSphereTestIntersect(maxTime, *secondBox, *secondVelocity, probe, DAT_145c08da0))
    {
        const NiBox& box = secondBox->box;
        const float time = contactTime;
        const NiPoint3 point = contactPoint;
        const NiPoint3 velocity = *secondVelocity;
        const NiPoint3 center = velocity * time + box.center;
        const NiPoint3 offset = point - center;
        NiPoint3 local = {
            box.axes[0].Dot(offset), box.axes[1].Dot(offset), box.axes[2].Dot(offset)
        };

        local.x = SnapToFace(local.x, box.extents[0]);
        local.y = SnapToFace(local.y, box.extents[1]);
        local.z = SnapToFace(local.z, box.extents[2]);

        contactPoint = center;
        NiPoint3 axis = box.axes[0];
        axis *= local.x;
        contactPoint += axis;
        axis = box.axes[1];
        axis *= local.y;
        contactPoint += axis;
        axis = box.axes[2];
        axis *= local.z;
        contactPoint += axis;
    }
}
}   // namespace f4m_141bebf90
