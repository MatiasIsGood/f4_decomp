// src/f4staging/f4blk_141be0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141be40f0
namespace f4m_141be40f0 {
extern float DAT_142c4caf0;
extern float DAT_142c4b194;

static inline float AbsValue(float value)
{
    return value < 0.0f ? -value : value;
}

// src: PDB 1.10.155
struct NiBoxBV_141be40f0 {
    void* vtable;
    float centerX;
    float centerY;
    float centerZ;
    float axis0X;
    float axis0Y;
    float axis0Z;
    float axis1X;
    float axis1Y;
    float axis1Z;
    float axis2X;
    float axis2Y;
    float axis2Z;
    float extent0;
    float extent1;
    float extent2;
};

// src: PDB 1.10.155
struct NiCapsuleBV_141be40f0 {
    void* vtable;
    float centerX;
    float centerY;
    float centerZ;
};

struct Intersector_141be40f0 {
    unsigned char opaque[0x60];
};

void FUN_141bfde70(Intersector_141be40f0* intersector, NiBoxBV_141be40f0* box,
                   NiCapsuleBV_141be40f0* capsule, float fTime, float f0, float f1,
                   unsigned int flags);
void FUN_141bfbcb0(Intersector_141be40f0* intersector, void* pointA, void* pointB);
int FUN_141bfbf10(Intersector_141be40f0* intersector);
void FUN_141bfbc90(Intersector_141be40f0* intersector);

bool FUN_141be40f0(float fTime, NiBoxBV_141be40f0* box, void* pointA,
                   NiCapsuleBV_141be40f0* capsule, void* pointB)
{
    float dx = capsule->centerX - box->centerX;
    float dy = capsule->centerY - box->centerY;
    float dz = capsule->centerZ - box->centerZ;

    if (AbsValue(dy * box->axis0Y + dx * box->axis0X + dz * box->axis0Z) <= box->extent0 &&
        AbsValue(dy * box->axis1Y + dx * box->axis1X + dz * box->axis1Z) <= box->extent1 &&
        AbsValue(dy * box->axis2Y + dx * box->axis2X + dz * box->axis2Z) <= box->extent2)
    {
        return true;
    }

    Intersector_141be40f0 intersector;
    FUN_141bfde70(&intersector, box, capsule, fTime, DAT_142c4b194, DAT_142c4caf0, 0x20);
    FUN_141bfbcb0(&intersector, pointA, pointB);
    bool result = FUN_141bfbf10(&intersector) == 3 || FUN_141bfbf10(&intersector) == 2;
    FUN_141bfbc90(&intersector);
    return result;
}
}   // namespace f4m_141be40f0

// @f4 0x141be4250
namespace f4m_141be4250 {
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

// src: PC_PDB_2019 0x141be4250 (class and function names)
// src: PDB 1.10.155 (base, member, accessors, parameter names)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiPoint3& GetCenter() const { return m_kBox.m_kCenter; }
    const NiPoint3* GetAxes() const { return m_kBox.m_akAxis; }
    const float* GetExtents() const { return m_kBox.m_afExtent; }

    static bool BoxTriTestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1);

    NiBox m_kBox;
};

// The tests are the library's test macros expanded in full, written with our own names: every parenthesis and
// block is the expansion's.

// Does the oriented box meet the triangle at any time from now to fTime, each moving with its own velocity? The
// box is held still and the triangle moves at the difference of the velocities; false as soon as one of the
// thirteen axes (the triangle's normal, the box's three axes, and each box axis crossed with each triangle edge)
// separates them over the whole time, true when none does.
bool NiBoxBV::BoxTriTestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
    const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1)
{
    const NiBoxBV& box = static_cast<const NiBoxBV&>(kBV0);

    const NiPoint3* axes = box.GetAxes();
    const float* extents = box.GetExtents();

    // the triangle's velocity as seen from the box
    NiPoint3 relativeVelocity = kV1;
    relativeVelocity -= kV0;

    // two edges from the first corner, their normal, and the first corner seen from the box's centre
    NiPoint3 offset;
    NiPoint3 edges[2];
    NiPoint3 normal;
    edges[0] = kVert1;
    edges[0] -= kVert0;
    edges[1] = kVert2;
    edges[1] -= kVert0;
    normal = edges[0].Cross(edges[1]);
    offset = kVert0;
    offset -= box.GetCenter();

    // the triangle's normal
    float axis0Normal = axes[0].Dot(normal);
    float axis1Normal = axes[1].Dot(normal);
    float axis2Normal = axes[2].Dot(normal);
    float radius = NiAbs(extents[0] * axis0Normal) + NiAbs(extents[1] * axis1Normal) + NiAbs(extents[2] * axis2Normal);
    float normalOffset = normal.Dot(offset);
    {
        if ((normalOffset) > (radius))
        {
            if ((normalOffset) + ((fTime) * (normal).Dot(relativeVelocity)) > (radius))
                return false;
        }
        else if ((normalOffset) < -(radius))
        {
            if ((normalOffset) + ((fTime) * (normal).Dot(relativeVelocity)) < -(radius))
                return false;
        }
    }

    // the box's axis 0
    float axis0Offset = axes[0].Dot(offset);
    float axis0Edge0 = axes[0].Dot(edges[0]);
    float axis0Edge1 = axes[0].Dot(edges[1]);
    float axis0Velocity = axes[0].Dot(relativeVelocity);
    {
        if ((axis0Offset) > (extents[0]))
        {
            float lowest;
            if ((axis0Edge0) > 0.0f)
            {
                if ((axis0Edge1) >= 0.0f)
                {
                    if ((axis0Offset) + ((fTime) * (axis0Velocity)) > (extents[0]))
                        return false;
                }
                else
                {
                    lowest = (axis0Offset) + (axis0Edge1);
                    if ((lowest > (extents[0])) && (lowest + ((fTime) * (axis0Velocity)) > (extents[0])))
                        return false;
                }
            }
            else if ((axis0Edge1) <= (axis0Edge0))
            {
                lowest = (axis0Offset) + (axis0Edge1);
                if ((lowest > (extents[0])) && (lowest + ((fTime) * (axis0Velocity)) > (extents[0])))
                    return false;
            }
            else
            {
                lowest = (axis0Offset) + (axis0Edge0);
                if ((lowest > (extents[0])) && (lowest + ((fTime) * (axis0Velocity)) > (extents[0])))
                    return false;
            }
        }
        else if ((axis0Offset) < -(extents[0]))
        {
            float highest;
            if ((axis0Edge0) <= 0.0f)
            {
                if ((axis0Edge1) <= 0.0f)
                {
                    if ((axis0Offset) + ((fTime) * (axis0Velocity)) < -(extents[0]))
                        return false;
                }
                else
                {
                    highest = (axis0Offset) + (axis0Edge1);
                    if ((highest < -(extents[0])) && (highest + ((fTime) * (axis0Velocity)) < -(extents[0])))
                        return false;
                }
            }
            else if ((axis0Edge1) >= (axis0Edge0))
            {
                highest = (axis0Offset) + (axis0Edge1);
                if ((highest < -(extents[0])) && (highest + ((fTime) * (axis0Velocity)) < -(extents[0])))
                    return false;
            }
            else
            {
                highest = (axis0Offset) + (axis0Edge0);
                if ((highest < -(extents[0])) && (highest + ((fTime) * (axis0Velocity)) < -(extents[0])))
                    return false;
            }
        }
    }

    // the box's axis 1
    float axis1Offset = axes[1].Dot(offset);
    float axis1Edge0 = axes[1].Dot(edges[0]);
    float axis1Edge1 = axes[1].Dot(edges[1]);
    float axis1Velocity = axes[1].Dot(relativeVelocity);
    {
        if ((axis1Offset) > (extents[1]))
        {
            float lowest;
            if ((axis1Edge0) > 0.0f)
            {
                if ((axis1Edge1) >= 0.0f)
                {
                    if ((axis1Offset) + ((fTime) * (axis1Velocity)) > (extents[1]))
                        return false;
                }
                else
                {
                    lowest = (axis1Offset) + (axis1Edge1);
                    if ((lowest > (extents[1])) && (lowest + ((fTime) * (axis1Velocity)) > (extents[1])))
                        return false;
                }
            }
            else if ((axis1Edge1) <= (axis1Edge0))
            {
                lowest = (axis1Offset) + (axis1Edge1);
                if ((lowest > (extents[1])) && (lowest + ((fTime) * (axis1Velocity)) > (extents[1])))
                    return false;
            }
            else
            {
                lowest = (axis1Offset) + (axis1Edge0);
                if ((lowest > (extents[1])) && (lowest + ((fTime) * (axis1Velocity)) > (extents[1])))
                    return false;
            }
        }
        else if ((axis1Offset) < -(extents[1]))
        {
            float highest;
            if ((axis1Edge0) <= 0.0f)
            {
                if ((axis1Edge1) <= 0.0f)
                {
                    if ((axis1Offset) + ((fTime) * (axis1Velocity)) < -(extents[1]))
                        return false;
                }
                else
                {
                    highest = (axis1Offset) + (axis1Edge1);
                    if ((highest < -(extents[1])) && (highest + ((fTime) * (axis1Velocity)) < -(extents[1])))
                        return false;
                }
            }
            else if ((axis1Edge1) >= (axis1Edge0))
            {
                highest = (axis1Offset) + (axis1Edge1);
                if ((highest < -(extents[1])) && (highest + ((fTime) * (axis1Velocity)) < -(extents[1])))
                    return false;
            }
            else
            {
                highest = (axis1Offset) + (axis1Edge0);
                if ((highest < -(extents[1])) && (highest + ((fTime) * (axis1Velocity)) < -(extents[1])))
                    return false;
            }
        }
    }

    // the box's axis 2
    float axis2Offset = axes[2].Dot(offset);
    float axis2Edge0 = axes[2].Dot(edges[0]);
    float axis2Edge1 = axes[2].Dot(edges[1]);
    float axis2Velocity = axes[2].Dot(relativeVelocity);
    {
        if ((axis2Offset) > (extents[2]))
        {
            float lowest;
            if ((axis2Edge0) > 0.0f)
            {
                if ((axis2Edge1) >= 0.0f)
                {
                    if ((axis2Offset) + ((fTime) * (axis2Velocity)) > (extents[2]))
                        return false;
                }
                else
                {
                    lowest = (axis2Offset) + (axis2Edge1);
                    if ((lowest > (extents[2])) && (lowest + ((fTime) * (axis2Velocity)) > (extents[2])))
                        return false;
                }
            }
            else if ((axis2Edge1) <= (axis2Edge0))
            {
                lowest = (axis2Offset) + (axis2Edge1);
                if ((lowest > (extents[2])) && (lowest + ((fTime) * (axis2Velocity)) > (extents[2])))
                    return false;
            }
            else
            {
                lowest = (axis2Offset) + (axis2Edge0);
                if ((lowest > (extents[2])) && (lowest + ((fTime) * (axis2Velocity)) > (extents[2])))
                    return false;
            }
        }
        else if ((axis2Offset) < -(extents[2]))
        {
            float highest;
            if ((axis2Edge0) <= 0.0f)
            {
                if ((axis2Edge1) <= 0.0f)
                {
                    if ((axis2Offset) + ((fTime) * (axis2Velocity)) < -(extents[2]))
                        return false;
                }
                else
                {
                    highest = (axis2Offset) + (axis2Edge1);
                    if ((highest < -(extents[2])) && (highest + ((fTime) * (axis2Velocity)) < -(extents[2])))
                        return false;
                }
            }
            else if ((axis2Edge1) >= (axis2Edge0))
            {
                highest = (axis2Offset) + (axis2Edge1);
                if ((highest < -(extents[2])) && (highest + ((fTime) * (axis2Velocity)) < -(extents[2])))
                    return false;
            }
            else
            {
                highest = (axis2Offset) + (axis2Edge0);
                if ((highest < -(extents[2])) && (highest + ((fTime) * (axis2Velocity)) < -(extents[2])))
                    return false;
            }
        }
    }

    // the box's axis 0 crossed with edge 0
    NiPoint3 cross00;
    cross00 = axes[0].Cross(edges[0]);
    float cross00Offset = cross00.Dot(offset);
    float cross00Velocity = cross00.Dot(relativeVelocity);
    radius = NiAbs(extents[1] * axis2Edge0) + NiAbs(extents[2] * axis1Edge0);
    {
        if ((cross00Offset) > (radius))
        {
            if ((axis0Normal) >= 0.0f)
            {
                if ((cross00Offset) + ((fTime) * (cross00Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross00Offset) + (axis0Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross00Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross00Offset) < -(radius))
        {
            if ((axis0Normal) <= 0.0f)
            {
                if ((cross00Offset) + ((fTime) * (cross00Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross00Offset) + (axis0Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross00Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 0 crossed with edge 1
    NiPoint3 cross01;
    cross01 = axes[0].Cross(edges[1]);
    float cross01Offset = cross01.Dot(offset);
    float cross01Velocity = cross01.Dot(relativeVelocity);
    radius = NiAbs(extents[1] * axis2Edge1) + NiAbs(extents[2] * axis1Edge1);
    {
        if ((cross01Offset) > (radius))
        {
            if ((-axis0Normal) >= 0.0f)
            {
                if ((cross01Offset) + ((fTime) * (cross01Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross01Offset) + (-axis0Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross01Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross01Offset) < -(radius))
        {
            if ((-axis0Normal) <= 0.0f)
            {
                if ((cross01Offset) + ((fTime) * (cross01Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross01Offset) + (-axis0Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross01Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 0 crossed with the third edge (edge 1 minus edge 0)
    float axis1Edge2 = axis1Edge1 - axis1Edge0;
    float axis2Edge2 = axis2Edge1 - axis2Edge0;
    float cross02Offset = cross01Offset - cross00Offset;
    float cross02Velocity = cross01Velocity - cross00Velocity;
    radius = NiAbs(extents[1] * axis2Edge2) + NiAbs(extents[2] * axis1Edge2);
    {
        if ((cross02Offset) > (radius))
        {
            if ((-axis0Normal) >= 0.0f)
            {
                if ((cross02Offset) + ((fTime) * (cross02Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross02Offset) + (-axis0Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross02Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross02Offset) < -(radius))
        {
            if ((-axis0Normal) <= 0.0f)
            {
                if ((cross02Offset) + ((fTime) * (cross02Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross02Offset) + (-axis0Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross02Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 1 crossed with edge 0
    NiPoint3 cross10;
    cross10 = axes[1].Cross(edges[0]);
    float cross10Offset = cross10.Dot(offset);
    float cross10Velocity = cross10.Dot(relativeVelocity);
    radius = NiAbs(extents[0] * axis2Edge0) + NiAbs(extents[2] * axis0Edge0);
    {
        if ((cross10Offset) > (radius))
        {
            if ((axis1Normal) >= 0.0f)
            {
                if ((cross10Offset) + ((fTime) * (cross10Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross10Offset) + (axis1Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross10Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross10Offset) < -(radius))
        {
            if ((axis1Normal) <= 0.0f)
            {
                if ((cross10Offset) + ((fTime) * (cross10Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross10Offset) + (axis1Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross10Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 1 crossed with edge 1
    NiPoint3 cross11;
    cross11 = axes[1].Cross(edges[1]);
    float cross11Offset = cross11.Dot(offset);
    float cross11Velocity = cross11.Dot(relativeVelocity);
    radius = NiAbs(extents[0] * axis2Edge1) + NiAbs(extents[2] * axis0Edge1);
    {
        if ((cross11Offset) > (radius))
        {
            if ((-axis1Normal) >= 0.0f)
            {
                if ((cross11Offset) + ((fTime) * (cross11Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross11Offset) + (-axis1Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross11Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross11Offset) < -(radius))
        {
            if ((-axis1Normal) <= 0.0f)
            {
                if ((cross11Offset) + ((fTime) * (cross11Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross11Offset) + (-axis1Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross11Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 1 crossed with the third edge (edge 1 minus edge 0)
    float axis0Edge2 = axis0Edge1 - axis0Edge0;
    float cross12Offset = cross11Offset - cross10Offset;
    float cross12Velocity = cross11Velocity - cross10Velocity;
    radius = NiAbs(extents[0] * axis2Edge2) + NiAbs(extents[2] * axis0Edge2);
    {
        if ((cross12Offset) > (radius))
        {
            if ((-axis1Normal) >= 0.0f)
            {
                if ((cross12Offset) + ((fTime) * (cross12Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross12Offset) + (-axis1Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross12Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross12Offset) < -(radius))
        {
            if ((-axis1Normal) <= 0.0f)
            {
                if ((cross12Offset) + ((fTime) * (cross12Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross12Offset) + (-axis1Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross12Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 2 crossed with edge 0
    NiPoint3 cross20;
    cross20 = axes[2].Cross(edges[0]);
    float cross20Offset = cross20.Dot(offset);
    float cross20Velocity = cross20.Dot(relativeVelocity);
    radius = NiAbs(extents[0] * axis1Edge0) + NiAbs(extents[1] * axis0Edge0);
    {
        if ((cross20Offset) > (radius))
        {
            if ((axis2Normal) >= 0.0f)
            {
                if ((cross20Offset) + ((fTime) * (cross20Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross20Offset) + (axis2Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross20Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross20Offset) < -(radius))
        {
            if ((axis2Normal) <= 0.0f)
            {
                if ((cross20Offset) + ((fTime) * (cross20Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross20Offset) + (axis2Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross20Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 2 crossed with edge 1
    NiPoint3 cross21;
    cross21 = axes[2].Cross(edges[1]);
    float cross21Offset = cross21.Dot(offset);
    float cross21Velocity = cross21.Dot(relativeVelocity);
    radius = NiAbs(extents[0] * axis1Edge1) + NiAbs(extents[1] * axis0Edge1);
    {
        if ((cross21Offset) > (radius))
        {
            if ((-axis2Normal) >= 0.0f)
            {
                if ((cross21Offset) + ((fTime) * (cross21Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross21Offset) + (-axis2Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross21Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross21Offset) < -(radius))
        {
            if ((-axis2Normal) <= 0.0f)
            {
                if ((cross21Offset) + ((fTime) * (cross21Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross21Offset) + (-axis2Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross21Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 2 crossed with the third edge (edge 1 minus edge 0)
    float cross22Offset = cross21Offset - cross20Offset;
    float cross22Velocity = cross21Velocity - cross20Velocity;
    radius = NiAbs(extents[0] * axis1Edge2) + NiAbs(extents[1] * axis0Edge2);
    {
        if ((cross22Offset) > (radius))
        {
            if ((-axis2Normal) >= 0.0f)
            {
                if ((cross22Offset) + ((fTime) * (cross22Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross22Offset) + (-axis2Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross22Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross22Offset) < -(radius))
        {
            if ((-axis2Normal) <= 0.0f)
            {
                if ((cross22Offset) + ((fTime) * (cross22Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross22Offset) + (-axis2Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross22Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    return true;
}
}   // namespace f4m_141be4250
