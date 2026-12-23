// src/f4staging/f4blk_141be0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x141be5540
namespace f4m_141be5540 {
// src: PDB 1.10.155 (function name, parameter name)
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// src: PDB 1.10.155 (members, constructors, assignment, operators, Dot, Cross, SqrLength, Unitize, the index operator
// and its parameter)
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

    // the coordinates in order, x first
    float& operator[](int i)
    {
        float* first = &x;
        return first[i];
    }

    const float& operator[](int i) const
    {
        const float* first = &x;
        return first[i];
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

    NiPoint3 operator+(const NiPoint3& other) const
    {
        NiPoint3 sum(*this);
        sum += other;
        return sum;
    }

    NiPoint3 operator-(const NiPoint3& other) const
    {
        NiPoint3 difference(*this);
        difference -= other;
        return difference;
    }

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
    float SqrLength() const { return x * x + y * y + z * z; }
    void Unitize();

    NiPoint3 Cross(const NiPoint3& other) const
    {
        return NiPoint3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
};

inline NiPoint3 operator*(float scale, const NiPoint3& point)
{
    NiPoint3 scaled(point);
    scaled *= scale;
    return scaled;
}

// NiPoint3::UNIT_X (src: PDB 1.10.155), a static member the shared map does not name
extern const NiPoint3 DAT_1438487a0;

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

// src: PC_PDB_2019 0x141be5540 (class and function names); the shared symbol map (RefinePoint)
// src: PDB 1.10.155 (base, member, accessors, RefinePoint's and this function's parameter names)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiPoint3& GetCenter() const { return m_kBox.m_kCenter; }
    const NiPoint3& GetAxis(int iWhich) const { return m_kBox.m_akAxis[iWhich]; }
    const NiPoint3* GetAxes() const { return m_kBox.m_akAxis; }
    const float* GetExtents() const { return m_kBox.m_afExtent; }

    static bool BoxBoxFindIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
        const NiBoundingVolume& kBV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

protected:
    static void RefinePoint(float fTime, const NiBoxBV* pkBBV0, const NiPoint3* pkV0, const NiBoxBV* pkBBV1,
        const NiPoint3* pkV1, float& fIntrTime, NiPoint3& kIntrPt0);

    NiBox m_kBox;
};

// The tests and the contact-point steps are the library's test macros expanded in full, written with our
// own names: every parenthesis and block is the expansion's.

// When do two oriented boxes, each moving with its own velocity, first touch between now and fTime, where, and with
// which normals? The latest time any of the fifteen separating axes stops separating them is the contact time;
// false when one axis separates them for the whole time. The contact point is then built on the face, edge or
// corner that axis names, and refined onto the other box.
bool NiBoxBV::BoxBoxFindIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
    const NiBoundingVolume& kBV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
    NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    const float tolerance = 1e-06f;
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
    float startAlong0[3];           // the start offset along each axis of the first box
    float endAlong0[3];             // the end offset along each axis of the first box
    float startAlong1[3];           // the same along the second box's axes
    float endAlong1[3];
    float radius1Along0[3];         // the second box's radius along each axis of the first
    float radius0Along1[3];         // the first box's radius along each axis of the second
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

    // the axis that stops separating the boxes last, and on which side
    unsigned int hitAxis = 0;
    int hitSide = 0;
    fIntrTime = 0.0f;

    // the first box's first axis
    axisDot[0][0] = axes0[0].Dot(axes1[0]);
    axisDot[0][1] = axes0[0].Dot(axes1[1]);
    axisDot[0][2] = axes0[0].Dot(axes1[2]);
    startAlong0[0] = axes0[0].Dot(startOffset);
    endAlong0[0] = axes0[0].Dot(endOffset);
    absAxisDot[0][0] = NiAbs(axisDot[0][0]);
    absAxisDot[0][1] = NiAbs(axisDot[0][1]);
    absAxisDot[0][2] = NiAbs(axisDot[0][2]);
    radius1Along0[0] = (extent1[0] * absAxisDot[0][0]) + (extent1[1] * absAxisDot[0][1]) + (extent1[2] * absAxisDot[0][2]);
    reach = extent0[0] + radius1Along0[0];
    {
        float crossing;
        if ((startAlong0[0]) > (reach))
        {
            if ((endAlong0[0]) > (reach))
                return false;
            crossing = (fTime) * ((reach) - (startAlong0[0])) / ((endAlong0[0]) - (startAlong0[0]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (1);
                (hitSide) = 1;
            }
        }
        else if ((startAlong0[0]) < -(reach))
        {
            if ((endAlong0[0]) < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (startAlong0[0])) / ((endAlong0[0]) - (startAlong0[0]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (1);
                (hitSide) = -1;
            }
        }
    }

    // the first box's second axis
    axisDot[1][0] = axes0[1].Dot(axes1[0]);
    axisDot[1][1] = axes0[1].Dot(axes1[1]);
    axisDot[1][2] = axes0[1].Dot(axes1[2]);
    startAlong0[1] = axes0[1].Dot(startOffset);
    endAlong0[1] = axes0[1].Dot(endOffset);
    absAxisDot[1][0] = NiAbs(axisDot[1][0]);
    absAxisDot[1][1] = NiAbs(axisDot[1][1]);
    absAxisDot[1][2] = NiAbs(axisDot[1][2]);
    radius1Along0[1] = (extent1[0] * absAxisDot[1][0]) + (extent1[1] * absAxisDot[1][1]) + (extent1[2] * absAxisDot[1][2]);
    reach = extent0[1] + radius1Along0[1];
    {
        float crossing;
        if ((startAlong0[1]) > (reach))
        {
            if ((endAlong0[1]) > (reach))
                return false;
            crossing = (fTime) * ((reach) - (startAlong0[1])) / ((endAlong0[1]) - (startAlong0[1]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (2);
                (hitSide) = 1;
            }
        }
        else if ((startAlong0[1]) < -(reach))
        {
            if ((endAlong0[1]) < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (startAlong0[1])) / ((endAlong0[1]) - (startAlong0[1]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (2);
                (hitSide) = -1;
            }
        }
    }

    // the first box's third axis
    axisDot[2][0] = axes0[2].Dot(axes1[0]);
    axisDot[2][1] = axes0[2].Dot(axes1[1]);
    axisDot[2][2] = axes0[2].Dot(axes1[2]);
    startAlong0[2] = axes0[2].Dot(startOffset);
    endAlong0[2] = axes0[2].Dot(endOffset);
    absAxisDot[2][0] = NiAbs(axisDot[2][0]);
    absAxisDot[2][1] = NiAbs(axisDot[2][1]);
    absAxisDot[2][2] = NiAbs(axisDot[2][2]);
    radius1Along0[2] = (extent1[0] * absAxisDot[2][0]) + (extent1[1] * absAxisDot[2][1]) + (extent1[2] * absAxisDot[2][2]);
    reach = extent0[2] + radius1Along0[2];
    {
        float crossing;
        if ((startAlong0[2]) > (reach))
        {
            if ((endAlong0[2]) > (reach))
                return false;
            crossing = (fTime) * ((reach) - (startAlong0[2])) / ((endAlong0[2]) - (startAlong0[2]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (3);
                (hitSide) = 1;
            }
        }
        else if ((startAlong0[2]) < -(reach))
        {
            if ((endAlong0[2]) < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (startAlong0[2])) / ((endAlong0[2]) - (startAlong0[2]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (3);
                (hitSide) = -1;
            }
        }
    }

    // the second box's first axis
    startAlong1[0] = axes1[0].Dot(startOffset);
    endAlong1[0] = axes1[0].Dot(endOffset);
    radius0Along1[0] = (extent0[0] * absAxisDot[0][0]) + (extent0[1] * absAxisDot[1][0]) + (extent0[2] * absAxisDot[2][0]);
    reach = radius0Along1[0] + extent1[0];
    {
        float crossing;
        if ((startAlong1[0]) > (reach))
        {
            if ((endAlong1[0]) > (reach))
                return false;
            crossing = (fTime) * ((reach) - (startAlong1[0])) / ((endAlong1[0]) - (startAlong1[0]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (4);
                (hitSide) = 1;
            }
        }
        else if ((startAlong1[0]) < -(reach))
        {
            if ((endAlong1[0]) < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (startAlong1[0])) / ((endAlong1[0]) - (startAlong1[0]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (4);
                (hitSide) = -1;
            }
        }
    }

    // the second box's second axis
    startAlong1[1] = axes1[1].Dot(startOffset);
    endAlong1[1] = axes1[1].Dot(endOffset);
    radius0Along1[1] = (extent0[0] * absAxisDot[0][1]) + (extent0[1] * absAxisDot[1][1]) + (extent0[2] * absAxisDot[2][1]);
    reach = radius0Along1[1] + extent1[1];
    {
        float crossing;
        if ((startAlong1[1]) > (reach))
        {
            if ((endAlong1[1]) > (reach))
                return false;
            crossing = (fTime) * ((reach) - (startAlong1[1])) / ((endAlong1[1]) - (startAlong1[1]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (5);
                (hitSide) = 1;
            }
        }
        else if ((startAlong1[1]) < -(reach))
        {
            if ((endAlong1[1]) < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (startAlong1[1])) / ((endAlong1[1]) - (startAlong1[1]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (5);
                (hitSide) = -1;
            }
        }
    }

    // the second box's third axis
    startAlong1[2] = axes1[2].Dot(startOffset);
    endAlong1[2] = axes1[2].Dot(endOffset);
    radius0Along1[2] = (extent0[0] * absAxisDot[0][2]) + ((extent0[1] * absAxisDot[1][2])) + (extent0[2] * absAxisDot[2][2]);
    reach = radius0Along1[2] + extent1[2];
    {
        float crossing;
        if ((startAlong1[2]) > (reach))
        {
            if ((endAlong1[2]) > (reach))
                return false;
            crossing = (fTime) * ((reach) - (startAlong1[2])) / ((endAlong1[2]) - (startAlong1[2]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (6);
                (hitSide) = 1;
            }
        }
        else if ((startAlong1[2]) < -(reach))
        {
            if ((endAlong1[2]) < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (startAlong1[2])) / ((endAlong1[2]) - (startAlong1[2]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (6);
                (hitSide) = -1;
            }
        }
    }

    // the first box's first axis crossed with the second box's first
    radius0 = (extent0[1] * absAxisDot[2][0]) + (extent0[2] * absAxisDot[1][0]);
    radius1 = (extent1[1] * absAxisDot[0][2]) + (extent1[2] * absAxisDot[0][1]);
    distance = (startAlong0[2] * axisDot[1][0]) - (startAlong0[1] * axisDot[2][0]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[2]) * (axisDot[1][0])) - ((endAlong0[1]) * (axisDot[2][0]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (7);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[2]) * (axisDot[1][0])) - ((endAlong0[1]) * (axisDot[2][0]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (7);
                (hitSide) = -1;
            }
        }
    }

    // the first box's first axis crossed with the second box's second
    radius0 = (extent0[1] * absAxisDot[2][1]) + (extent0[2] * absAxisDot[1][1]);
    radius1 = (extent1[0] * absAxisDot[0][2]) + (extent1[2] * absAxisDot[0][0]);
    distance = (startAlong0[2] * axisDot[1][1]) - (startAlong0[1] * axisDot[2][1]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[2]) * (axisDot[1][1])) - ((endAlong0[1]) * (axisDot[2][1]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (8);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[2]) * (axisDot[1][1])) - ((endAlong0[1]) * (axisDot[2][1]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (8);
                (hitSide) = -1;
            }
        }
    }

    // the first box's first axis crossed with the second box's third
    radius0 = (extent0[1] * absAxisDot[2][2]) + (extent0[2] * absAxisDot[1][2]);
    radius1 = (extent1[0] * absAxisDot[0][1]) + (extent1[1] * absAxisDot[0][0]);
    distance = (startAlong0[2] * axisDot[1][2]) - (startAlong0[1] * axisDot[2][2]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[2]) * (axisDot[1][2])) - ((endAlong0[1]) * (axisDot[2][2]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (9);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[2]) * (axisDot[1][2])) - ((endAlong0[1]) * (axisDot[2][2]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (9);
                (hitSide) = -1;
            }
        }
    }

    // the first box's second axis crossed with the second box's first
    radius0 = (extent0[0] * absAxisDot[2][0]) + (extent0[2] * absAxisDot[0][0]);
    radius1 = (extent1[1] * absAxisDot[1][2]) + (extent1[2] * absAxisDot[1][1]);
    distance = (startAlong0[0] * axisDot[2][0]) - (startAlong0[2] * axisDot[0][0]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[0]) * (axisDot[2][0])) - ((endAlong0[2]) * (axisDot[0][0]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (10);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[0]) * (axisDot[2][0])) - ((endAlong0[2]) * (axisDot[0][0]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (10);
                (hitSide) = -1;
            }
        }
    }

    // the first box's second axis crossed with the second box's second
    radius0 = (extent0[0] * absAxisDot[2][1]) + (extent0[2] * absAxisDot[0][1]);
    radius1 = (extent1[0] * absAxisDot[1][2]) + (extent1[2] * absAxisDot[1][0]);
    distance = (startAlong0[0] * axisDot[2][1]) - (startAlong0[2] * axisDot[0][1]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[0]) * (axisDot[2][1])) - ((endAlong0[2]) * (axisDot[0][1]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (11);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[0]) * (axisDot[2][1])) - ((endAlong0[2]) * (axisDot[0][1]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (11);
                (hitSide) = -1;
            }
        }
    }

    // the first box's second axis crossed with the second box's third
    radius0 = (extent0[0] * absAxisDot[2][2]) + (extent0[2] * absAxisDot[0][2]);
    radius1 = (extent1[0] * absAxisDot[1][1]) + (extent1[1] * absAxisDot[1][0]);
    distance = (startAlong0[0] * axisDot[2][2]) - (startAlong0[2] * axisDot[0][2]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[0]) * (axisDot[2][2])) - ((endAlong0[2]) * (axisDot[0][2]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (12);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[0]) * (axisDot[2][2])) - ((endAlong0[2]) * (axisDot[0][2]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (12);
                (hitSide) = -1;
            }
        }
    }

    // the first box's third axis crossed with the second box's first
    radius0 = (extent0[0] * absAxisDot[1][0]) + (extent0[1] * absAxisDot[0][0]);
    radius1 = (extent1[1] * absAxisDot[2][2]) + (extent1[2] * absAxisDot[2][1]);
    distance = (startAlong0[1] * axisDot[0][0]) - (startAlong0[0] * axisDot[1][0]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[1]) * (axisDot[0][0])) - ((endAlong0[0]) * (axisDot[1][0]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (13);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[1]) * (axisDot[0][0])) - ((endAlong0[0]) * (axisDot[1][0]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (13);
                (hitSide) = -1;
            }
        }
    }

    // the first box's third axis crossed with the second box's second
    radius0 = (extent0[0] * absAxisDot[1][1]) + (extent0[1] * absAxisDot[0][1]);
    radius1 = (extent1[0] * absAxisDot[2][2]) + (extent1[2] * absAxisDot[2][0]);
    distance = (startAlong0[1] * axisDot[0][1]) - (startAlong0[0] * axisDot[1][1]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[1]) * (axisDot[0][1])) - ((endAlong0[0]) * (axisDot[1][1]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (14);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[1]) * (axisDot[0][1])) - ((endAlong0[0]) * (axisDot[1][1]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (14);
                (hitSide) = -1;
            }
        }
    }

    // the first box's third axis crossed with the second box's third
    radius0 = (extent0[0] * absAxisDot[1][2]) + (extent0[1] * absAxisDot[0][2]);
    radius1 = (extent1[0] * absAxisDot[2][1]) + (extent1[1] * absAxisDot[2][0]);
    distance = (startAlong0[1] * axisDot[0][2]) - (startAlong0[0] * axisDot[1][2]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[1]) * (axisDot[0][2])) - ((endAlong0[0]) * (axisDot[1][2]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (15);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[1]) * (axisDot[0][2])) - ((endAlong0[0]) * (axisDot[1][2]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (15);
                (hitSide) = -1;
            }
        }
    }

    // the contact point, on the feature the last separating axis names
    int row, column;
    float coefficient0[3], coefficient1[3], along0, along1, denominator, term;
    NiPoint3 offsetAtHit;

    switch (hitAxis)
    {
        case 0:  // already touching: the middle of the centres
        {
            kIntrPt = box0.GetCenter();
            kIntrPt += box1.GetCenter();
            kIntrPt *= 0.5f;

            if (bCalcNormals)
            {
                kNormal0 = kIntrPt;
                kNormal0 -= box0.GetCenter();
            }

            break;
        }
        case 1:  // a face of the first box
        case 2:
        case 3:
        {
            row = hitAxis - 1;

            {
                if ((axisDot[row][0]) > 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else if ((axisDot[row][0]) < 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((axisDot[row][1]) > 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else if ((axisDot[row][1]) < 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            {
                if ((axisDot[row][2]) > 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else if ((axisDot[row][2]) < 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }

            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box1).GetCenter()[k] + ((fIntrTime) * (kV1)[k]) + (coefficient1)[0] * (box1).GetAxis(0)[k] + (coefficient1)[1] * (box1).GetAxis(1)[k] + (coefficient1)[2] * (box1).GetAxis(2)[k];
                }
            }

            // the point lies on the second box; bring it onto the first too
            RefinePoint(fTime, &box1, &kV1, &box0, &kV0, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[row];
                else
                    kNormal0 = axes0[row];
                kNormal1 = -kNormal0;
            }

            return true;
        }
        case 4:  // a face of the second box
        case 5:
        case 6:
        {
            column = hitAxis - 4;

            {
                if ((axisDot[0][column]) > 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else if ((axisDot[0][column]) < 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((axisDot[1][column]) > 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else if ((axisDot[1][column]) < 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((axisDot[2][column]) > 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else if ((axisDot[2][column]) < 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }

            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes1[column];
                else
                    kNormal0 = axes1[column];
                kNormal1 = -kNormal0;
            }

            return true;
        }
        case 7:  // the first box's first axis crossed with the second box's first: an edge of each
        {
            {
                if ((axisDot[2][0]) > 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else if ((axisDot[2][0]) < 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((axisDot[1][0]) > 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else if ((axisDot[1][0]) < 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }
            {
                if ((axisDot[0][2]) > 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else if ((axisDot[0][2]) < 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            {
                if ((axisDot[0][1]) > 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else if ((axisDot[0][1]) < 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }
            denominator = 1.0f - (axisDot[0][0] * axisDot[0][0]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[0].Dot(offsetAtHit);
                along1 = axes1[0].Dot(offsetAtHit);
                term = (axisDot[1][0] * coefficient0[1]) + (axisDot[2][0] * coefficient0[2]) - along1;
                coefficient0[0] = (along0 + (axisDot[0][0] * term) + (axisDot[0][1] * coefficient1[1]) + (axisDot[0][2] * coefficient1[2])) / denominator;
            }
            else
            {
                coefficient0[0] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[0].Cross(axes1[0]);
                else
                    kNormal0 = axes0[0].Cross(axes1[0]);
            }

            break;
        }
        case 8:  // the first box's first axis crossed with the second box's second: an edge of each
        {
            {
                if ((axisDot[2][1]) > 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else if ((axisDot[2][1]) < 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((axisDot[1][1]) > 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else if ((axisDot[1][1]) < 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }
            {
                if ((axisDot[0][2]) > 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else if ((axisDot[0][2]) < 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((axisDot[0][0]) > 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else if ((axisDot[0][0]) < 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }
            denominator = 1.0f - (axisDot[0][1] * axisDot[0][1]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[0].Dot(offsetAtHit);
                along1 = axes1[1].Dot(offsetAtHit);
                term = (axisDot[1][1] * coefficient0[1]) + (axisDot[2][1] * coefficient0[2]) - along1;
                coefficient0[0] = (along0 + (axisDot[0][1] * term) + (axisDot[0][0] * coefficient1[0]) + (axisDot[0][2] * coefficient1[2])) / denominator;
            }
            else
            {
                coefficient0[0] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[0].Cross(axes1[1]);
                else
                    kNormal0 = axes0[0].Cross(axes1[1]);
            }

            break;
        }
        case 9:  // the first box's first axis crossed with the second box's third: an edge of each
        {
            {
                if ((axisDot[2][2]) > 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else if ((axisDot[2][2]) < 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((axisDot[1][2]) > 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else if ((axisDot[1][2]) < 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }
            {
                if ((axisDot[0][1]) > 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else if ((axisDot[0][1]) < 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((axisDot[0][0]) > 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else if ((axisDot[0][0]) < 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            denominator = 1.0f - (axisDot[0][2] * axisDot[0][2]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[0].Dot(offsetAtHit);
                along1 = axes1[2].Dot(offsetAtHit);
                term = (axisDot[1][2] * coefficient0[1]) + (axisDot[2][2] * coefficient0[2]) - along1;
                coefficient0[0] = (along0 + (axisDot[0][2] * term) + (axisDot[0][0] * coefficient1[0]) + (axisDot[0][1] * coefficient1[1])) / denominator;
            }
            else
            {
                coefficient0[0] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[0].Cross(axes1[2]);
                else
                    kNormal0 = axes0[0].Cross(axes1[2]);
            }

            break;
        }
        case 10:  // the first box's second axis crossed with the second box's first: an edge of each
        {
            {
                if ((axisDot[2][0]) > 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else if ((axisDot[2][0]) < 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((axisDot[0][0]) > 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else if ((axisDot[0][0]) < 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }
            {
                if ((axisDot[1][2]) > 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else if ((axisDot[1][2]) < 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            {
                if ((axisDot[1][1]) > 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else if ((axisDot[1][1]) < 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }
            denominator = 1.0f - (axisDot[1][0] * axisDot[1][0]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[1].Dot(offsetAtHit);
                along1 = axes1[0].Dot(offsetAtHit);
                term = (axisDot[0][0] * coefficient0[0]) + (axisDot[2][0] * coefficient0[2]) - along1;
                coefficient0[1] = (along0 + (axisDot[1][0] * term) + (axisDot[1][1] * coefficient1[1]) + (axisDot[1][2] * coefficient1[2])) / denominator;
            }
            else
            {
                coefficient0[1] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[1].Cross(axes1[0]);
                else
                    kNormal0 = axes0[1].Cross(axes1[0]);
            }

            break;
        }
        case 11:  // the first box's second axis crossed with the second box's second: an edge of each
        {
            {
                if ((axisDot[2][1]) > 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else if ((axisDot[2][1]) < 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((axisDot[0][1]) > 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else if ((axisDot[0][1]) < 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }
            {
                if ((axisDot[1][2]) > 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else if ((axisDot[1][2]) < 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((axisDot[1][0]) > 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else if ((axisDot[1][0]) < 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }
            denominator = 1.0f - (axisDot[1][1] * axisDot[1][1]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[1].Dot(offsetAtHit);
                along1 = axes1[1].Dot(offsetAtHit);
                term = (axisDot[0][1] * coefficient0[0]) + (axisDot[2][1] * coefficient0[2]) - along1;
                coefficient0[1] = (along0 + (axisDot[1][1] * term) + (axisDot[1][0] * coefficient1[0]) + (axisDot[1][2] * coefficient1[2])) / denominator;
            }
            else
            {
                coefficient0[1] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[1].Cross(axes1[1]);
                else
                    kNormal0 = axes0[1].Cross(axes1[1]);
            }

            break;
        }
        case 12:  // the first box's second axis crossed with the second box's third: an edge of each
        {
            {
                if ((axisDot[2][2]) > 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else if ((axisDot[2][2]) < 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((axisDot[0][2]) > 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else if ((axisDot[0][2]) < 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }
            {
                if ((axisDot[1][1]) > 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else if ((axisDot[1][1]) < 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((axisDot[1][0]) > 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else if ((axisDot[1][0]) < 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            denominator = 1.0f - (axisDot[1][2] * axisDot[1][2]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[1].Dot(offsetAtHit);
                along1 = axes1[2].Dot(offsetAtHit);
                term = (axisDot[0][2] * coefficient0[0]) + (axisDot[2][2] * coefficient0[2]) - along1;
                coefficient0[1] = (along0 + (axisDot[1][2] * term) + (axisDot[1][0] * coefficient1[0]) + (axisDot[1][1] * coefficient1[1])) / denominator;
            }
            else
            {
                coefficient0[1] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[1].Cross(axes1[2]);
                else
                    kNormal0 = axes0[1].Cross(axes1[2]);
            }

            break;
        }
        case 13:  // the first box's third axis crossed with the second box's first: an edge of each
        {
            {
                if ((axisDot[1][0]) > 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else if ((axisDot[1][0]) < 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((axisDot[0][0]) > 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else if ((axisDot[0][0]) < 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((axisDot[2][2]) > 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else if ((axisDot[2][2]) < 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            {
                if ((axisDot[2][1]) > 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else if ((axisDot[2][1]) < 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }
            denominator = 1.0f - (axisDot[2][0] * axisDot[2][0]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[2].Dot(offsetAtHit);
                along1 = axes1[0].Dot(offsetAtHit);
                term = (axisDot[0][0] * coefficient0[0]) + (axisDot[1][0] * coefficient0[1]) - along1;
                coefficient0[2] = (along0 + (axisDot[2][0] * term) + (axisDot[2][1] * coefficient1[1]) + (axisDot[2][2] * coefficient1[2])) / denominator;
            }
            else
            {
                coefficient0[2] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[2].Cross(axes1[0]);
                else
                    kNormal0 = axes0[2].Cross(axes1[0]);
            }

            break;
        }
        case 14:  // the first box's third axis crossed with the second box's second: an edge of each
        {
            {
                if ((axisDot[1][1]) > 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else if ((axisDot[1][1]) < 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((axisDot[0][1]) > 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else if ((axisDot[0][1]) < 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((axisDot[2][2]) > 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else if ((axisDot[2][2]) < 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((axisDot[2][0]) > 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else if ((axisDot[2][0]) < 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }
            denominator = 1.0f - (axisDot[2][1] * axisDot[2][1]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[2].Dot(offsetAtHit);
                along1 = axes1[1].Dot(offsetAtHit);
                term = (axisDot[0][1] * coefficient0[0]) + (axisDot[1][1] * coefficient0[1]) - along1;
                coefficient0[2] = (along0 + (axisDot[2][1] * term) + (axisDot[2][0] * coefficient1[0]) + (axisDot[2][2] * coefficient1[2])) / denominator;
            }
            else
            {
                coefficient0[2] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[2].Cross(axes1[1]);
                else
                    kNormal0 = axes0[2].Cross(axes1[1]);
            }

            break;
        }
        case 15:  // the first box's third axis crossed with the second box's third: an edge of each
        {
            {
                if ((axisDot[1][2]) > 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else if ((axisDot[1][2]) < 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((axisDot[0][2]) > 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else if ((axisDot[0][2]) < 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((axisDot[2][1]) > 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else if ((axisDot[2][1]) < 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((axisDot[2][0]) > 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else if ((axisDot[2][0]) < 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            denominator = 1.0f - (axisDot[2][2] * axisDot[2][2]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[2].Dot(offsetAtHit);
                along1 = axes1[2].Dot(offsetAtHit);
                term = (axisDot[0][2] * coefficient0[0]) + (axisDot[1][2] * coefficient0[1]) - along1;
                coefficient0[2] = (along0 + (axisDot[2][2] * term) + (axisDot[2][0] * coefficient1[0]) + (axisDot[2][1] * coefficient1[1])) / denominator;
            }
            else
            {
                coefficient0[2] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[2].Cross(axes1[2]);
                else
                    kNormal0 = axes0[2].Cross(axes1[2]);
            }

            break;
        }
    }

    if (bCalcNormals)
    {
        // scaled to length 1 only when it is not already
        const float squaredLength = kNormal0.SqrLength();
        if (NiAbs(squaredLength - 1.0f) > FLT_EPSILON)
        {
            if (squaredLength > FLT_EPSILON)
                kNormal0.Unitize();
            else
                kNormal0 = DAT_1438487a0;
        }
        kNormal1 = -kNormal0;
    }

    return true;
}
}   // namespace f4m_141be5540
