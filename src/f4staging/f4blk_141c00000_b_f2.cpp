// src/f4staging/f4blk_141c00000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <float.h>

// @f4 0x141c0ba70
namespace f4m_141c0ba70 {
// src: PC_PDB_2019 0x141c0ba70 (function name)
// src: PDB 1.10.155 (class, member and parameter names, layouts)
class NiOBBRoot;

// src: PDB 1.10.155 (members, constructors, assignment, the difference, the dot product, Unitize)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    // scaled to unit length, or the zero vector when too short to scale
    void Unitize()
    {
        float length = sqrtf(x * x + y * y + z * z);
        if (length > 1e-06f)
        {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        }
        else
        {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, ComputeNormal and its parameters)
class NiOBBox
{
public:
    void ComputeNormal(const NiPoint3& p, NiPoint3& normal) const;

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// The normal of the world box at the point p on it: the box's axis across which it is flat, if it is flat, otherwise
// the normal of the ellipsoid through the box's corners, scaled to unit length.
void NiOBBox::ComputeNormal(const NiPoint3& p, NiPoint3& normal) const
{
    NiPoint3 extents(m_wExtent[0], m_wExtent[1], m_wExtent[2]);
    extents.Unitize();

    const float flatness = 1e-04f;
    if (extents.x <= flatness)
    {
        normal = m_wBasis[0];
        return;
    }
    if (extents.y <= flatness)
    {
        normal = m_wBasis[1];
        return;
    }
    if (extents.z <= flatness)
    {
        normal = m_wBasis[2];
        return;
    }

    NiPoint3 offset = p - m_wCenter;
    normal.x = (offset * m_wBasis[0]) / (m_wExtent[0] * m_wExtent[0]);
    normal.y = (offset * m_wBasis[1]) / (m_wExtent[1] * m_wExtent[1]);
    normal.z = (offset * m_wBasis[2]) / (m_wExtent[2] * m_wExtent[2]);
    normal.Unitize();
}
}   // namespace f4m_141c0ba70

// @f4 0x141c0bc10
namespace f4m_141c0bc10 {
// src: PC_PDB_2019 0x141c0bc10 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)
class NiOBBRoot;

// src: PDB 1.10.155 (NiAbs and its parameter): the absolute value through the float overload of fabs
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// src: PDB 1.10.155 (members, constructors, the difference, the dot product)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, GetWorldCenter, GetWorldBasis, GetWorldExtent, TestIntersection and its parameters)
class NiOBBox
{
public:
    const NiPoint3& GetWorldCenter() const { return m_wCenter; }
    const NiPoint3* GetWorldBasis() const { return m_wBasis; }
    const float* GetWorldExtent() const { return m_wExtent; }

    int TestIntersection(const NiPoint3& origin, const NiPoint3& dir);

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// Whether the line through origin along dir meets the world box ahead of origin: the slabs between each axis's two
// faces are clipped to the parameter range that lies inside all three; a line parallel to a slab must start inside it.
// 1 for a hit, 0 for a miss.
int NiOBBox::TestIntersection(const NiPoint3& origin, const NiPoint3& dir)
{
    float nearest = -FLT_MAX;
    float farthest = FLT_MAX;

    const NiPoint3* axes = GetWorldBasis();

    float afExtent[3] =
    {
        NiAbs(GetWorldExtent()[0]),
        NiAbs(GetWorldExtent()[1]),
        NiAbs(GetWorldExtent()[2])
    };

    NiPoint3 offset = GetWorldCenter() - origin;

    for (int i = 0; i < 3; i++)
    {
        float along = axes[i] * offset;
        float speed = axes[i] * dir;

        // 1e-07: the smallest slope that is not taken as parallel
        if (NiAbs(speed) > 1e-07f)
        {
            float inverse = 1.0f / speed;
            float entry = (along + afExtent[i]) * inverse;
            float exit = (along - afExtent[i]) * inverse;
            if (entry > exit)
            {
                float swap = entry;
                entry = exit;
                exit = swap;
            }

            if (entry > nearest)
            {
                nearest = entry;
            }

            if (exit < farthest)
            {
                farthest = exit;
            }

            if (nearest > farthest || farthest < 0.0f)
            {
                return 0;
            }
        }
        else if (NiAbs(along) > afExtent[i])
        {
            return 0;
        }
    }

    return 1;
}
}   // namespace f4m_141c0bc10

// @f4 0x141c0bdf0
namespace f4m_141c0bdf0 {
struct BoxVector
{
    float x, y, z;
    BoxVector& operator=(const BoxVector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct BoxFrame
{
    BoxVector center;
    BoxVector axis[3];
    BoxVector extent;
};

struct RayBox
{
    BoxFrame model, world;
};

int FUN_141c0bdf0(const RayBox& box, const BoxVector& origin, const BoxVector& direction,
                  float& distance, BoxVector& normal)
{
    float entry = -FLT_MAX;
    float exit = FLT_MAX;
    int entryAxis = -1;
    int exitAxis = -1;
    const BoxVector offset = { box.world.center.x - origin.x, box.world.center.y - origin.y, box.world.center.z - origin.z };
    float halfSize[3] = { fabsf(box.world.extent.x), fabsf(box.world.extent.y), fabsf(box.world.extent.z) };
    const BoxVector* worldAxis = box.world.axis;
    for (int i = 0; i < 3; ++i) {
        const BoxVector& axis = worldAxis[i];
        float projected = axis.x * offset.x + axis.y * offset.y + axis.z * offset.z;
        float slope = axis.x * direction.x + axis.y * direction.y + axis.z * direction.z;
        if (fabsf(slope) > 1e-7f) {
            float inverse = 1.0f / slope;
            float nearTime = (projected + halfSize[i]) * inverse;
            float farTime = (projected - halfSize[i]) * inverse;
            if (nearTime > farTime) {
                float swap = nearTime;
                nearTime = farTime;
                farTime = swap;
            }
            if (nearTime > entry) {
                entry = nearTime;
                entryAxis = i;
            }
            if (farTime < exit) {
                exit = farTime;
                exitAxis = i;
            }
            if (entry > exit || exit < 0.0f)
                return 0;
        } else if (fabsf(projected) > halfSize[i]) {
            return 0;
        }
    }

    const BoxVector* axes = box.world.axis;
    if (entry > 0.0f) {
        distance = entry;
        normal = axes[entryAxis];
    } else {
        distance = exit;
        if (exitAxis == -1)
            return 0;
        normal = axes[exitAxis];
    }
    if (normal.x * direction.x + normal.y * direction.y + normal.z * direction.z > 0.0f) {
        normal.x = -normal.x;
        normal.y = -normal.y;
        normal.z = -normal.z;
    }
    return 1;
}
}   // namespace f4m_141c0bdf0
