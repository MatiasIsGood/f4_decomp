// src/f4staging/f4blk_141be0000_8_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141be8ab0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141be8ab0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameter name)
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// Our own helper: the cross product, returned through the three-float constructor.
// Q14: kept for the bytes; NiPoint3::Cross in the shared header fills a named local instead, and with it 10,645 bytes differ (13,024 B instead of 12,920).
inline NiPoint3 CrossProduct(const NiPoint3& first, const NiPoint3& second)
{
    return NiPoint3(first.y * second.z - first.z * second.y, first.z * second.x - first.x * second.z,
        first.x * second.y - first.y * second.x);
}

// src: PDB 1.10.155 (members)
class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

class NiStream;

// src: PDB 1.10.155 (class and members; the slots after the destructor are not used here)
class NiBoundingVolume
{
public:
    virtual void LoadBinary(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual ~NiBoundingVolume();
};

// src: PC_PDB_2019 0x141be8ab0 (class and function names)
// src: PDB 1.10.155 (base, member, accessors, parameter names)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiPoint3& GetCenter() const { return m_kBox.m_kCenter; }
    const NiPoint3* GetAxes() const { return m_kBox.m_akAxis; }
    const float* GetExtents() const { return m_kBox.m_afExtent; }

    static bool BoxTriFindIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1, float& fIntrTime,
        NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1);

    NiBox m_kBox;
};

// The tests and the contact-point steps are the library's test macros expanded in full, written with our own names: every
// parenthesis and block is the expansion's. Along each axis the triangle's projection starts at its first corner's
// offset and moves with the relative velocity; the box's projection reaches the same way to both sides. A test
// returns false when the axis separates the two for the whole time; otherwise it records the latest time the axis
// stops separating them, the side, and which corner of the triangle comes in first.

// When does the oriented box, moving at kV0, first touch the triangle moving at kV1, between now and fTime, and
// where? The box is held still and the triangle moves at the difference of the velocities. The latest time any of
// the thirteen separating axes stops separating them is the contact time; false when one axis separates them for the
// whole time. The contact point is built on the feature that axis names; the normals are the triangle's.
bool NiBoxBV::BoxTriFindIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
    const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1, float& fIntrTime,
    NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    const NiBoxBV& box = static_cast<const NiBoxBV&>(kBV0);

    const NiPoint3* axes = box.GetAxes();
    const float* extents = box.GetExtents();

    // the triangle's velocity as seen from the box
    NiPoint3 relativeVelocity = kV1;
    relativeVelocity -= kV0;

    // the edges from the first corner (the third is filled in when needed), their normal, and the first corner seen
    // from the box's centre
    NiPoint3 offset;
    NiPoint3 edges[3];
    NiPoint3 normal;
    edges[0] = kVert1;
    edges[0] -= kVert0;
    edges[1] = kVert2;
    edges[1] -= kVert0;
    normal = CrossProduct(edges[0], edges[1]);
    offset = kVert0;
    offset -= box.GetCenter();

    // the axis that stops separating the box and the triangle last, the triangle's corner there, and the side
    unsigned int hitAxis = 0;
    unsigned int hitCorner = 0;
    int hitSide = 0;
    fIntrTime = 0.0f;
    int axisIndex;

    // the triangle's normal
    float axisNormal[3];
    axisNormal[0] = axes[0].Dot(normal);
    axisNormal[1] = axes[1].Dot(normal);
    axisNormal[2] = axes[2].Dot(normal);
    float radius = (extents[0] * NiAbs(axisNormal[0])) + (extents[1] * NiAbs(axisNormal[1])) + (extents[2] * NiAbs(axisNormal[2]));
    float normalOffset = normal.Dot(offset);
    {
        float crossing, approach;
        if ((normalOffset) > (radius))
        {
            approach = (normal).Dot(relativeVelocity);
            if ((normalOffset) + ((fTime) * approach) > (radius))
                return false;
            crossing = ((radius) - (normalOffset)) / approach;
            if (crossing > (fIntrTime))
            {
                (fIntrTime) = crossing;
                (hitAxis) = (1);
                (hitSide) = 1;
            }
        }
        else if ((normalOffset) < -(radius))
        {
            approach = (normal).Dot(relativeVelocity);
            if ((normalOffset) + ((fTime) * approach) < -(radius))
                return false;
            crossing = -((radius) + (normalOffset)) / approach;
            if (crossing > (fIntrTime))
            {
                (fIntrTime) = crossing;
                (hitAxis) = (1);
                (hitSide) = -1;
            }
        }
    }

    float axisOffset[3];
    float axisEdge[3][3];

    // the box's three axes
    for (axisIndex = 0; axisIndex < 3; axisIndex++)
    {
        axisOffset[axisIndex] = axes[axisIndex].Dot(offset);
        axisEdge[axisIndex][0] = axes[axisIndex].Dot(edges[0]);
        axisEdge[axisIndex][1] = axes[axisIndex].Dot(edges[1]);
        float axisVelocity = axes[axisIndex].Dot(relativeVelocity);
        {
            float crossing;
            if ((axisOffset[axisIndex]) > (extents[axisIndex]))
            {
                float lowest;
                if ((axisEdge[axisIndex][0]) > 0.0f)
                {
                    if ((axisEdge[axisIndex][1]) >= 0.0f)
                    {
                        if ((axisOffset[axisIndex]) + ((fTime) * (axisVelocity)) > (extents[axisIndex]))
                            return false;
                        crossing = ((extents[axisIndex]) - (axisOffset[axisIndex])) / (axisVelocity);
                        if (crossing > (fIntrTime))
                        {
                            (fIntrTime) = crossing;
                            (hitAxis) = (axisIndex + 2);
                            (hitCorner) = 0;
                            (hitSide) = 1;
                        }
                    }
                    else
                    {
                        lowest = (axisOffset[axisIndex]) + (axisEdge[axisIndex][1]);
                        if (lowest > (extents[axisIndex]))
                        {
                            if (lowest + ((fTime) * (axisVelocity)) > (extents[axisIndex]))
                                return false;
                            crossing = ((extents[axisIndex]) - lowest) / (axisVelocity);
                            if (crossing > (fIntrTime))
                            {
                                (fIntrTime) = crossing;
                                (hitAxis) = (axisIndex + 2);
                                (hitCorner) = 2;
                                (hitSide) = 1;
                            }
                        }
                    }
                }
                else if ((axisEdge[axisIndex][1]) <= (axisEdge[axisIndex][0]))
                {
                    lowest = (axisOffset[axisIndex]) + (axisEdge[axisIndex][1]);
                    if (lowest > (extents[axisIndex]))
                    {
                        if (lowest + ((fTime) * (axisVelocity)) > (extents[axisIndex]))
                            return false;
                        crossing = ((extents[axisIndex]) - lowest) / (axisVelocity);
                        if (crossing > (fIntrTime))
                        {
                            (fIntrTime) = crossing;
                            (hitAxis) = (axisIndex + 2);
                            (hitCorner) = 2;
                            (hitSide) = 1;
                        }
                    }
                }
                else
                {
                    lowest = (axisOffset[axisIndex]) + (axisEdge[axisIndex][0]);
                    if (lowest > (extents[axisIndex]))
                    {
                        if (lowest + ((fTime) * (axisVelocity)) > (extents[axisIndex]))
                            return false;
                        crossing = ((extents[axisIndex]) - lowest) / (axisVelocity);
                        if (crossing > (fIntrTime))
                        {
                            (fIntrTime) = crossing;
                            (hitAxis) = (axisIndex + 2);
                            (hitCorner) = 1;
                            (hitSide) = 1;
                        }
                    }
                }
            }
            else if ((axisOffset[axisIndex]) < -(extents[axisIndex]))
            {
                float highest;
                if ((axisEdge[axisIndex][0]) <= 0.0f)
                {
                    if ((axisEdge[axisIndex][1]) <= 0.0f)
                    {
                        if ((axisOffset[axisIndex]) + ((fTime) * (axisVelocity)) < -(extents[axisIndex]))
                            return false;
                        crossing = -((extents[axisIndex]) + (axisOffset[axisIndex])) / (axisVelocity);
                        if (crossing > (fIntrTime))
                        {
                            (fIntrTime) = crossing;
                            (hitAxis) = (axisIndex + 2);
                            (hitCorner) = 0;
                            (hitSide) = -1;
                        }
                    }
                    else
                    {
                        highest = (axisOffset[axisIndex]) + (axisEdge[axisIndex][1]);
                        if (highest < -(extents[axisIndex]))
                        {
                            if (highest + ((fTime) * (axisVelocity)) < -(extents[axisIndex]))
                                return false;
                            crossing = -((extents[axisIndex]) + highest) / (axisVelocity);
                            if (crossing > (fIntrTime))
                            {
                                (fIntrTime) = crossing;
                                (hitAxis) = (axisIndex + 2);
                                (hitCorner) = 2;
                                (hitSide) = -1;
                            }
                        }
                    }
                }
                else if ((axisEdge[axisIndex][1]) >= (axisEdge[axisIndex][0]))
                {
                    highest = (axisOffset[axisIndex]) + (axisEdge[axisIndex][1]);
                    if (highest < -(extents[axisIndex]))
                    {
                        if (highest + ((fTime) * (axisVelocity)) < -(extents[axisIndex]))
                            return false;
                        crossing = -((extents[axisIndex]) + highest) / (axisVelocity);
                        if (crossing > (fIntrTime))
                        {
                            (fIntrTime) = crossing;
                            (hitAxis) = (axisIndex + 2);
                            (hitCorner) = 2;
                            (hitSide) = -1;
                        }
                    }
                }
                else
                {
                    highest = (axisOffset[axisIndex]) + (axisEdge[axisIndex][0]);
                    if (highest < -(extents[axisIndex]))
                    {
                        if (highest + ((fTime) * (axisVelocity)) < -(extents[axisIndex]))
                            return false;
                        crossing = -((extents[axisIndex]) + highest) / (axisVelocity);
                        if (crossing > (fIntrTime))
                        {
                            (fIntrTime) = crossing;
                            (hitAxis) = (axisIndex + 2);
                            (hitCorner) = 1;
                            (hitSide) = -1;
                        }
                    }
                }
            }
        }
    }

    // the box's first axis crossed with edge 0
    NiPoint3 cross00;
    cross00 = CrossProduct(axes[0], edges[0]);
    float cross00Offset = cross00.Dot(offset);
    float cross00Velocity = cross00.Dot(relativeVelocity);
    radius = (extents[1] * NiAbs(axisEdge[2][0])) + (extents[2] * NiAbs(axisEdge[1][0]));
    {
        float crossing;
        if ((cross00Offset) > (radius))
        {
            if ((axisNormal[0]) >= 0.0f)
            {
                if ((cross00Offset) + ((fTime) * (cross00Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross00Offset)) / (cross00Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (5);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross00Offset) + (axisNormal[0]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross00Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross00Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (5);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross00Offset) < -(radius))
        {
            if ((axisNormal[0]) <= 0.0f)
            {
                if ((cross00Offset) + ((fTime) * (cross00Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross00Offset)) / (cross00Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (5);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross00Offset) + (axisNormal[0]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross00Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross00Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (5);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's first axis crossed with edge 1
    NiPoint3 cross01;
    cross01 = CrossProduct(axes[0], edges[1]);
    float cross01Offset = cross01.Dot(offset);
    float cross01Velocity = cross01.Dot(relativeVelocity);
    radius = (extents[1] * NiAbs(axisEdge[2][1])) + (extents[2] * NiAbs(axisEdge[1][1]));
    {
        float crossing;
        if ((cross01Offset) > (radius))
        {
            if ((-axisNormal[0]) >= 0.0f)
            {
                if ((cross01Offset) + ((fTime) * (cross01Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross01Offset)) / (cross01Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (6);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross01Offset) + (-axisNormal[0]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross01Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross01Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (6);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross01Offset) < -(radius))
        {
            if ((-axisNormal[0]) <= 0.0f)
            {
                if ((cross01Offset) + ((fTime) * (cross01Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross01Offset)) / (cross01Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (6);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross01Offset) + (-axisNormal[0]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross01Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross01Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (6);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's first axis crossed with the third edge (edge 1 minus edge 0)
    axisEdge[1][2] = axisEdge[1][1] - axisEdge[1][0];
    axisEdge[2][2] = axisEdge[2][1] - axisEdge[2][0];
    float cross02Offset = cross01Offset - cross00Offset;
    float cross02Velocity = cross01Velocity - cross00Velocity;
    radius = (extents[1] * NiAbs(axisEdge[2][2])) + (extents[2] * NiAbs(axisEdge[1][2]));
    {
        float crossing;
        if ((cross02Offset) > (radius))
        {
            if ((-axisNormal[0]) >= 0.0f)
            {
                if ((cross02Offset) + ((fTime) * (cross02Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross02Offset)) / (cross02Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (7);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross02Offset) + (-axisNormal[0]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross02Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross02Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (7);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross02Offset) < -(radius))
        {
            if ((-axisNormal[0]) <= 0.0f)
            {
                if ((cross02Offset) + ((fTime) * (cross02Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross02Offset)) / (cross02Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (7);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross02Offset) + (-axisNormal[0]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross02Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross02Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (7);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's second axis crossed with edge 0
    NiPoint3 cross10;
    cross10 = CrossProduct(axes[1], edges[0]);
    float cross10Offset = cross10.Dot(offset);
    float cross10Velocity = cross10.Dot(relativeVelocity);
    radius = (extents[0] * NiAbs(axisEdge[2][0])) + (extents[2] * NiAbs(axisEdge[0][0]));
    {
        float crossing;
        if ((cross10Offset) > (radius))
        {
            if ((axisNormal[1]) >= 0.0f)
            {
                if ((cross10Offset) + ((fTime) * (cross10Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross10Offset)) / (cross10Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (8);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross10Offset) + (axisNormal[1]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross10Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross10Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (8);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross10Offset) < -(radius))
        {
            if ((axisNormal[1]) <= 0.0f)
            {
                if ((cross10Offset) + ((fTime) * (cross10Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross10Offset)) / (cross10Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (8);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross10Offset) + (axisNormal[1]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross10Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross10Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (8);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's second axis crossed with edge 1
    NiPoint3 cross11;
    cross11 = CrossProduct(axes[1], edges[1]);
    float cross11Offset = cross11.Dot(offset);
    float cross11Velocity = cross11.Dot(relativeVelocity);
    radius = (extents[0] * NiAbs(axisEdge[2][1])) + (extents[2] * NiAbs(axisEdge[0][1]));
    {
        float crossing;
        if ((cross11Offset) > (radius))
        {
            if ((-axisNormal[1]) >= 0.0f)
            {
                if ((cross11Offset) + ((fTime) * (cross11Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross11Offset)) / (cross11Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (9);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross11Offset) + (-axisNormal[1]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross11Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross11Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (9);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross11Offset) < -(radius))
        {
            if ((-axisNormal[1]) <= 0.0f)
            {
                if ((cross11Offset) + ((fTime) * (cross11Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross11Offset)) / (cross11Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (9);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross11Offset) + (-axisNormal[1]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross11Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross11Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (9);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's second axis crossed with the third edge (edge 1 minus edge 0)
    axisEdge[0][2] = axisEdge[0][1] - axisEdge[0][0];
    float cross12Offset = cross11Offset - cross10Offset;
    float cross12Velocity = cross11Velocity - cross10Velocity;
    radius = (extents[0] * NiAbs(axisEdge[2][2])) + (extents[2] * NiAbs(axisEdge[0][2]));
    {
        float crossing;
        if ((cross12Offset) > (radius))
        {
            if ((-axisNormal[1]) >= 0.0f)
            {
                if ((cross12Offset) + ((fTime) * (cross12Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross12Offset)) / (cross12Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (10);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross12Offset) + (-axisNormal[1]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross12Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross12Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (10);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross12Offset) < -(radius))
        {
            if ((-axisNormal[1]) <= 0.0f)
            {
                if ((cross12Offset) + ((fTime) * (cross12Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross12Offset)) / (cross12Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (10);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross12Offset) + (-axisNormal[1]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross12Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross12Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (10);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's third axis crossed with edge 0
    NiPoint3 cross20;
    cross20 = CrossProduct(axes[2], edges[0]);
    float cross20Offset = cross20.Dot(offset);
    float cross20Velocity = cross20.Dot(relativeVelocity);
    radius = (extents[0] * NiAbs(axisEdge[1][0])) + (extents[1] * NiAbs(axisEdge[0][0]));
    {
        float crossing;
        if ((cross20Offset) > (radius))
        {
            if ((axisNormal[2]) >= 0.0f)
            {
                if ((cross20Offset) + ((fTime) * (cross20Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross20Offset)) / (cross20Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (11);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross20Offset) + (axisNormal[2]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross20Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross20Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (11);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross20Offset) < -(radius))
        {
            if ((axisNormal[2]) <= 0.0f)
            {
                if ((cross20Offset) + ((fTime) * (cross20Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross20Offset)) / (cross20Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (11);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross20Offset) + (axisNormal[2]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross20Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross20Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (11);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's third axis crossed with edge 1
    NiPoint3 cross21;
    cross21 = CrossProduct(axes[2], edges[1]);
    float cross21Offset = cross21.Dot(offset);
    float cross21Velocity = cross21.Dot(relativeVelocity);
    radius = (extents[0] * NiAbs(axisEdge[1][1])) + (extents[1] * NiAbs(axisEdge[0][1]));
    {
        float crossing;
        if ((cross21Offset) > (radius))
        {
            if ((-axisNormal[2]) >= 0.0f)
            {
                if ((cross21Offset) + ((fTime) * (cross21Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross21Offset)) / (cross21Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (12);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross21Offset) + (-axisNormal[2]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross21Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross21Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (12);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross21Offset) < -(radius))
        {
            if ((-axisNormal[2]) <= 0.0f)
            {
                if ((cross21Offset) + ((fTime) * (cross21Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross21Offset)) / (cross21Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (12);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross21Offset) + (-axisNormal[2]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross21Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross21Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (12);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's third axis crossed with the third edge (edge 1 minus edge 0)
    float cross22Offset = cross21Offset - cross20Offset;
    float cross22Velocity = cross21Velocity - cross20Velocity;
    radius = (extents[0] * NiAbs(axisEdge[1][2])) + (extents[1] * NiAbs(axisEdge[0][2]));
    {
        float crossing;
        if ((cross22Offset) > (radius))
        {
            if ((-axisNormal[2]) >= 0.0f)
            {
                if ((cross22Offset) + ((fTime) * (cross22Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross22Offset)) / (cross22Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (13);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross22Offset) + (-axisNormal[2]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross22Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross22Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (13);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross22Offset) < -(radius))
        {
            if ((-axisNormal[2]) <= 0.0f)
            {
                if ((cross22Offset) + ((fTime) * (cross22Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross22Offset)) / (cross22Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (13);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross22Offset) + (-axisNormal[2]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross22Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross22Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (13);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the contact point, on the feature the last separating axis names
    float coefficient[3];
    float numerator;
    float offsetCrossDot[3];
    float crossDot[3][3];
    NiPoint3 offsetCross[3];
    NiPoint3 cross02;
    NiPoint3 cross12;
    NiPoint3 cross22;

    switch (hitAxis)
    {
        case 0:  // already touching: a point from the triangle's corners and the box's centre, as the game computes it
        {
            const float oneThird = 1.0f / 3.0f;  // Q14: one third by name, kept for the bytes (the PDB lists no such local; without it 128 bytes differ)
            kIntrPt = kVert0;
            kIntrPt += kVert1;
            kIntrPt += kVert2;
            kIntrPt *= 0.5f * oneThird;
            kIntrPt += box.GetCenter();
            break;
        }
        case 1:  // the triangle's normal: a corner of the box
        {
            {
                if ((axisNormal[0]) > 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else if ((axisNormal[0]) < 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((axisNormal[1]) > 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else if ((axisNormal[1]) < 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            {
                if ((axisNormal[2]) > 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else if ((axisNormal[2]) < 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 2:  // a box axis: a corner of the triangle
        case 3:
        case 4:
        {
            if (hitCorner == 0)
            {
                kIntrPt = kV1;
                kIntrPt *= fIntrTime;
                kIntrPt += kVert0;
            }
            else if (hitCorner == 1)
            {
                kIntrPt = kV1;
                kIntrPt *= fIntrTime;
                kIntrPt += edges[0];
                kIntrPt += kVert0;
            }
            else
            {
                kIntrPt = kV1;
                kIntrPt *= fIntrTime;
                kIntrPt += edges[1];
                kIntrPt += kVert0;
            }
            break;
        }
        case 5:  // the box's first axis crossed with edge 0: an edge of each
        {
            {
                if ((axisEdge[2][0]) > 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else if ((axisEdge[2][0]) < 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            {
                if ((axisEdge[1][0]) > 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else if ((axisEdge[1][0]) < 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[0] = CrossProduct(offset, edges[0]);
            offsetCrossDot[0] = cross00.Dot(offsetCross[0]);
            crossDot[0][0] = cross00.Dot(cross00);
            crossDot[1][0] = cross00.Dot(cross10);
            crossDot[2][0] = cross00.Dot(cross20);
            numerator = offsetCrossDot[0] - (crossDot[1][0] * coefficient[1]) - (crossDot[2][0] * coefficient[2]);
            if (hitCorner == 0)
                coefficient[0] = numerator / crossDot[0][0];
            else
                coefficient[0] = (numerator - cross00.Dot(normal)) / crossDot[0][0];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 6:  // the box's first axis crossed with edge 1: an edge of each
        {
            {
                if ((axisEdge[2][1]) > 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else if ((axisEdge[2][1]) < 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            {
                if ((axisEdge[1][1]) > 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else if ((axisEdge[1][1]) < 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[1] = CrossProduct(offset, edges[1]);
            offsetCrossDot[1] = cross01.Dot(offsetCross[1]);
            crossDot[0][1] = cross01.Dot(cross01);
            crossDot[1][1] = cross01.Dot(cross11);
            crossDot[2][1] = cross01.Dot(cross21);
            numerator = offsetCrossDot[1] - (crossDot[1][1] * coefficient[1]) - (crossDot[2][1] * coefficient[2]);
            if (hitCorner == 0)
                coefficient[0] = numerator / crossDot[0][1];
            else
                coefficient[0] = (numerator + cross01.Dot(normal)) / crossDot[0][1];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 7:  // the box's first axis crossed with edge 2: an edge of each
        {
            edges[2] = edges[1];
            edges[2] -= edges[0];
            cross02 = CrossProduct(axes[0], edges[2]);
            cross12 = CrossProduct(axes[1], edges[2]);
            cross22 = CrossProduct(axes[2], edges[2]);

            {
                if ((axisEdge[2][2]) > 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else if ((axisEdge[2][2]) < 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            {
                if ((axisEdge[1][2]) > 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else if ((axisEdge[1][2]) < 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[2] = CrossProduct(offset, edges[2]);
            offsetCrossDot[2] = cross02.Dot(offsetCross[2]);
            crossDot[0][2] = cross02.Dot(cross02);
            crossDot[1][2] = cross02.Dot(cross12);
            crossDot[2][2] = cross02.Dot(cross22);
            numerator = offsetCrossDot[2] - (crossDot[1][2] * coefficient[1]) - (crossDot[2][2] * coefficient[2]);
            if (hitCorner == 0)
                coefficient[0] = numerator / crossDot[0][2];
            else
                coefficient[0] = (numerator + cross02.Dot(normal)) / crossDot[0][2];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 8:  // the box's second axis crossed with edge 0: an edge of each
        {
            {
                if ((axisEdge[2][0]) > 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else if ((axisEdge[2][0]) < 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((axisEdge[0][0]) > 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else if ((axisEdge[0][0]) < 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[0] = CrossProduct(offset, edges[0]);
            offsetCrossDot[0] = cross10.Dot(offsetCross[0]);
            crossDot[0][0] = cross10.Dot(cross00);
            crossDot[1][0] = cross10.Dot(cross10);
            crossDot[2][0] = cross10.Dot(cross20);
            numerator = offsetCrossDot[0] - (crossDot[0][0] * coefficient[0]) - (crossDot[2][0] * coefficient[2]);
            if (hitCorner == 0)
                coefficient[1] = numerator / crossDot[1][0];
            else
                coefficient[1] = (numerator - cross10.Dot(normal)) / crossDot[1][0];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 9:  // the box's second axis crossed with edge 1: an edge of each
        {
            {
                if ((axisEdge[2][1]) > 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else if ((axisEdge[2][1]) < 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((axisEdge[0][1]) > 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else if ((axisEdge[0][1]) < 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[1] = CrossProduct(offset, edges[1]);
            offsetCrossDot[1] = cross11.Dot(offsetCross[1]);
            crossDot[0][1] = cross11.Dot(cross01);
            crossDot[1][1] = cross11.Dot(cross11);
            crossDot[2][1] = cross11.Dot(cross21);
            numerator = offsetCrossDot[1] - (crossDot[0][1] * coefficient[0]) - (crossDot[2][1] * coefficient[2]);
            if (hitCorner == 0)
                coefficient[1] = numerator / crossDot[1][1];
            else
                coefficient[1] = (numerator + cross11.Dot(normal)) / crossDot[1][1];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 10:  // the box's second axis crossed with edge 2: an edge of each
        {
            edges[2] = edges[1];
            edges[2] -= edges[0];
            cross02 = CrossProduct(axes[0], edges[2]);
            cross12 = CrossProduct(axes[1], edges[2]);
            cross22 = CrossProduct(axes[2], edges[2]);

            {
                if ((axisEdge[2][2]) > 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else if ((axisEdge[2][2]) < 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((axisEdge[0][2]) > 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else if ((axisEdge[0][2]) < 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[2] = CrossProduct(offset, edges[2]);
            offsetCrossDot[2] = cross12.Dot(offsetCross[2]);
            crossDot[0][2] = cross12.Dot(cross02);
            crossDot[1][2] = cross12.Dot(cross12);
            crossDot[2][2] = cross12.Dot(cross22);
            numerator = offsetCrossDot[2] - (crossDot[0][2] * coefficient[0]) - (crossDot[2][2] * coefficient[2]);
            if (hitCorner == 0)
                coefficient[1] = numerator / crossDot[1][2];
            else
                coefficient[1] = (numerator + cross12.Dot(normal)) / crossDot[1][2];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 11:  // the box's third axis crossed with edge 0: an edge of each
        {
            {
                if ((axisEdge[1][0]) > 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else if ((axisEdge[1][0]) < 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((axisEdge[0][0]) > 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else if ((axisEdge[0][0]) < 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[0] = CrossProduct(offset, edges[0]);
            offsetCrossDot[0] = cross20.Dot(offsetCross[0]);
            crossDot[0][0] = cross20.Dot(cross00);
            crossDot[1][0] = cross20.Dot(cross10);
            crossDot[2][0] = cross20.Dot(cross20);
            numerator = offsetCrossDot[0] - (crossDot[0][0] * coefficient[0]) - (crossDot[1][0] * coefficient[1]);
            if (hitCorner == 0)
                coefficient[2] = numerator / crossDot[2][0];
            else
                coefficient[2] = (numerator - cross20.Dot(normal)) / crossDot[2][0];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 12:  // the box's third axis crossed with edge 1: an edge of each
        {
            {
                if ((axisEdge[1][1]) > 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else if ((axisEdge[1][1]) < 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((axisEdge[0][1]) > 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else if ((axisEdge[0][1]) < 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[1] = CrossProduct(offset, edges[1]);
            offsetCrossDot[1] = cross21.Dot(offsetCross[1]);
            crossDot[0][1] = cross21.Dot(cross01);
            crossDot[1][1] = cross21.Dot(cross11);
            crossDot[2][1] = cross21.Dot(cross21);
            numerator = offsetCrossDot[1] - (crossDot[0][1] * coefficient[0]) - (crossDot[1][1] * coefficient[1]);
            if (hitCorner == 0)
                coefficient[2] = numerator / crossDot[2][1];
            else
                coefficient[2] = (numerator + cross21.Dot(normal)) / crossDot[2][1];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 13:  // the box's third axis crossed with edge 2: an edge of each
        {
            edges[2] = edges[1];
            edges[2] -= edges[0];
            cross02 = CrossProduct(axes[0], edges[2]);
            cross12 = CrossProduct(axes[1], edges[2]);
            cross22 = CrossProduct(axes[2], edges[2]);

            {
                if ((axisEdge[1][2]) > 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else if ((axisEdge[1][2]) < 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((axisEdge[0][2]) > 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else if ((axisEdge[0][2]) < 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[2] = CrossProduct(offset, edges[2]);
            offsetCrossDot[2] = cross22.Dot(offsetCross[2]);
            crossDot[0][2] = cross22.Dot(cross02);
            crossDot[1][2] = cross22.Dot(cross12);
            crossDot[2][2] = cross22.Dot(cross22);
            numerator = offsetCrossDot[2] - (crossDot[0][2] * coefficient[0]) - (crossDot[1][2] * coefficient[1]);
            if (hitCorner == 0)
                coefficient[2] = numerator / crossDot[2][2];
            else
                coefficient[2] = (numerator + cross22.Dot(normal)) / crossDot[2][2];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
    }

    // the normals are the triangle's, scaled to length 1
    if (bCalcNormals)
    {
        kNormal1 = normal;
        kNormal1.Unitize();
        kNormal0 = -kNormal1;
    }

    return true;
}
}   // namespace f4m_141be8ab0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
