// src/f4staging/f4blk_141c00000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c093f0
namespace f4m_141c093f0 {
// src: PDB 1.10.155 (function name, parameter name)
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// src: PDB 1.10.155 (members, constructors, assignment, operators)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    NiPoint3(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    float operator*(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
};

inline NiPoint3 operator*(float scale, const NiPoint3& point)
{
    return NiPoint3(scale * point.x, scale * point.y, scale * point.z);
}

// src: PDB 1.10.155 (slot 0, members, accessors)
class NiOBBRoot
{
public:
    virtual ~NiOBBRoot();

    float GetDeltaTime() const { return m_fDeltaTime; }
    const NiPoint3& GetVelocity() const { return m_velocity; }

    float m_fDeltaTime;
    uint8_t unknown00c[0x10];
    NiPoint3 m_velocity;
    uint8_t unknown028[0x58];
};

// src: PC_PDB_2019 0x141c093f0 (class and function name)
// src: PDB 1.10.155 (members, parameter names, the locals C, x and y)
class NiOBBox
{
public:
    int FindIntersection(const NiOBBox& box, float& t, NiPoint3& p);

    uint8_t unknown000[0x3c];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// Which axis kept the boxes apart the longest: one of this box's axes, one of the other box's, or the cross
// product of one from each.
enum
{
    kAxisNone,
    kAxisThis0,
    kAxisThis1,
    kAxisThis2,
    kAxisBox0,
    kAxisBox1,
    kAxisBox2,
    kAxisEdge00,
    kAxisEdge01,
    kAxisEdge02,
    kAxisEdge10,
    kAxisEdge11,
    kAxisEdge12,
    kAxisEdge20,
    kAxisEdge21,
    kAxisEdge22
};

// When and where do two moving oriented boxes first touch during the root's time step? Returns 0 when one axis
// separates them over the whole step. Otherwise t is the latest time at which an axis stops separating them and p
// the point of contact on the feature that axis names.
int NiOBBox::FindIntersection(const NiOBBox& box, float& t, NiPoint3& p)
{
    const NiPoint3* thisAxis = m_wBasis;
    const NiPoint3* boxAxis = box.m_wBasis;
    const float* thisExtent = m_wExtent;
    const float* boxExtent = box.m_wExtent;

    float thisRadius, boxRadius, reach, startDistance, endDistance;

    // Kept for the edge-pair axes: the dot product of every pair of axes, and the offset of the centres along
    // this box's axes at the start and at the end of the step.
    float C[3][3];
    float startOffset[3], endOffset[3];

    NiPoint3 centerOffset = box.m_wCenter - m_wCenter;
    NiPoint3 relativeVelocity = box.m_pRoot->GetVelocity() - m_pRoot->GetVelocity();

    float deltaTime = m_pRoot->GetDeltaTime();

    int axis = kAxisNone, direction = 0;
    float crossingTime, latestTime = 0.0f;

    // This box's first axis.
    C[0][0] = thisAxis[0] * boxAxis[0];
    C[0][1] = thisAxis[0] * boxAxis[1];
    C[0][2] = thisAxis[0] * boxAxis[2];
    startDistance = startOffset[0] = thisAxis[0] * centerOffset;
    endDistance = endOffset[0] = startOffset[0] + deltaTime * (relativeVelocity * thisAxis[0]);
    thisRadius = NiAbs(thisExtent[0]);
    boxRadius = NiAbs(boxExtent[0] * C[0][0]) + NiAbs(boxExtent[1] * C[0][1]) +
        NiAbs(boxExtent[2] * C[0][2]);
    reach = thisRadius + boxRadius;
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisThis0;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisThis0;
            direction = -1;
        }
    }

    // This box's second axis.
    C[1][0] = thisAxis[1] * boxAxis[0];
    C[1][1] = thisAxis[1] * boxAxis[1];
    C[1][2] = thisAxis[1] * boxAxis[2];
    // As in the game, the tests of the second and third axes still use the first axis's two distances.
    startOffset[1] = thisAxis[1] * centerOffset;
    endOffset[1] = startOffset[1] + deltaTime * (thisAxis[1] * relativeVelocity);
    thisRadius = NiAbs(thisExtent[1]);
    boxRadius = NiAbs(boxExtent[0] * C[1][0]) + NiAbs(boxExtent[1] * C[1][1]) +
        NiAbs(boxExtent[2] * C[1][2]);
    reach = thisRadius + boxRadius;
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisThis1;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisThis1;
            direction = -1;
        }
    }

    // This box's third axis.
    C[2][0] = thisAxis[2] * boxAxis[0];
    C[2][1] = thisAxis[2] * boxAxis[1];
    C[2][2] = thisAxis[2] * boxAxis[2];
    startOffset[2] = thisAxis[2] * centerOffset;
    endOffset[2] = startOffset[2] + deltaTime * (thisAxis[2] * relativeVelocity);
    thisRadius = NiAbs(thisExtent[2]);
    boxRadius = NiAbs(boxExtent[0] * C[2][0]) + NiAbs(boxExtent[1] * C[2][1]) +
        NiAbs(boxExtent[2] * C[2][2]);
    reach = thisRadius + boxRadius;
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisThis2;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisThis2;
            direction = -1;
        }
    }

    // The other box's first axis.
    thisRadius = NiAbs(thisExtent[0] * C[0][0]) + NiAbs(thisExtent[1] * C[1][0]) +
        NiAbs(thisExtent[2] * C[2][0]);
    boxRadius = NiAbs(boxExtent[0]);
    reach = thisRadius + boxRadius;
    startDistance = boxAxis[0] * centerOffset;
    endDistance = startDistance + deltaTime * (boxAxis[0] * relativeVelocity);
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisBox0;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisBox0;
            direction = -1;
        }
    }

    // The other box's second axis.
    thisRadius = NiAbs(thisExtent[0] * C[0][1]) + NiAbs(thisExtent[1] * C[1][1]) +
        NiAbs(thisExtent[2] * C[2][1]);
    boxRadius = NiAbs(boxExtent[1]);
    reach = thisRadius + boxRadius;
    startDistance = boxAxis[1] * centerOffset;
    endDistance = startDistance + deltaTime * (boxAxis[1] * relativeVelocity);
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisBox1;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisBox1;
            direction = -1;
        }
    }

    // The other box's third axis.
    thisRadius = NiAbs(thisExtent[0] * C[0][2]) + NiAbs(thisExtent[1] * C[1][2]) +
        NiAbs(thisExtent[2] * C[2][2]);
    boxRadius = NiAbs(boxExtent[2]);
    reach = thisRadius + boxRadius;
    startDistance = boxAxis[2] * centerOffset;
    endDistance = startDistance + deltaTime * (boxAxis[2] * relativeVelocity);
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisBox2;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisBox2;
            direction = -1;
        }
    }

    // The cross product of this box's first axis and the other's first.
    thisRadius = NiAbs(thisExtent[1] * C[2][0]) + NiAbs(thisExtent[2] * C[1][0]);
    boxRadius = NiAbs(boxExtent[1] * C[0][2]) + NiAbs(boxExtent[2] * C[0][1]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[2] * C[1][0] - startOffset[1] * C[2][0];
    endDistance = endOffset[2] * C[1][0] - endOffset[1] * C[2][0];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge00;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge00;
            direction = -1;
        }
    }

    // The cross product of this box's first axis and the other's second.
    thisRadius = NiAbs(thisExtent[1] * C[2][1]) + NiAbs(thisExtent[2] * C[1][1]);
    boxRadius = NiAbs(boxExtent[0] * C[0][2]) + NiAbs(boxExtent[2] * C[0][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[2] * C[1][1] - startOffset[1] * C[2][1];
    endDistance = endOffset[2] * C[1][1] - endOffset[1] * C[2][1];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge01;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge01;
            direction = -1;
        }
    }

    // The cross product of this box's first axis and the other's third.
    thisRadius = NiAbs(thisExtent[1] * C[2][2]) + NiAbs(thisExtent[2] * C[1][2]);
    boxRadius = NiAbs(boxExtent[0] * C[0][1]) + NiAbs(boxExtent[1] * C[0][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[2] * C[1][2] - startOffset[1] * C[2][2];
    endDistance = endOffset[2] * C[1][2] - endOffset[1] * C[2][2];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge02;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge02;
            direction = -1;
        }
    }

    // The cross product of this box's second axis and the other's first.
    thisRadius = NiAbs(thisExtent[0] * C[2][0]) + NiAbs(thisExtent[2] * C[0][0]);
    boxRadius = NiAbs(boxExtent[1] * C[1][2]) + NiAbs(boxExtent[2] * C[1][1]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[0] * C[2][0] - startOffset[2] * C[0][0];
    endDistance = endOffset[0] * C[2][0] - endOffset[2] * C[0][0];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge10;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge10;
            direction = -1;
        }
    }

    // The cross product of this box's second axis and the other's second.
    thisRadius = NiAbs(thisExtent[0] * C[2][1]) + NiAbs(thisExtent[2] * C[0][1]);
    boxRadius = NiAbs(boxExtent[0] * C[1][2]) + NiAbs(boxExtent[2] * C[1][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[0] * C[2][1] - startOffset[2] * C[0][1];
    endDistance = endOffset[0] * C[2][1] - endOffset[2] * C[0][1];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge11;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge11;
            direction = -1;
        }
    }

    // The cross product of this box's second axis and the other's third.
    thisRadius = NiAbs(thisExtent[0] * C[2][2]) + NiAbs(thisExtent[2] * C[0][2]);
    boxRadius = NiAbs(boxExtent[0] * C[1][1]) + NiAbs(boxExtent[1] * C[1][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[0] * C[2][2] - startOffset[2] * C[0][2];
    endDistance = endOffset[0] * C[2][2] - endOffset[2] * C[0][2];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge12;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge12;
            direction = -1;
        }
    }

    // The cross product of this box's third axis and the other's first.
    thisRadius = NiAbs(thisExtent[0] * C[1][0]) + NiAbs(thisExtent[1] * C[0][0]);
    boxRadius = NiAbs(boxExtent[1] * C[2][2]) + NiAbs(boxExtent[2] * C[2][1]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[1] * C[0][0] - startOffset[0] * C[1][0];
    endDistance = endOffset[1] * C[0][0] - endOffset[0] * C[1][0];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge20;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge20;
            direction = -1;
        }
    }

    // The cross product of this box's third axis and the other's second.
    thisRadius = NiAbs(thisExtent[0] * C[1][1]) + NiAbs(thisExtent[1] * C[0][1]);
    boxRadius = NiAbs(boxExtent[0] * C[2][2]) + NiAbs(boxExtent[2] * C[2][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[1] * C[0][1] - startOffset[0] * C[1][1];
    endDistance = endOffset[1] * C[0][1] - endOffset[0] * C[1][1];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge21;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge21;
            direction = -1;
        }
    }

    // The cross product of this box's third axis and the other's third.
    thisRadius = NiAbs(thisExtent[0] * C[1][2]) + NiAbs(thisExtent[1] * C[0][2]);
    boxRadius = NiAbs(boxExtent[0] * C[2][1]) + NiAbs(boxExtent[1] * C[2][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[1] * C[0][2] - startOffset[0] * C[1][2];
    endDistance = endOffset[1] * C[0][2] - endOffset[0] * C[1][2];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge22;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge22;
            direction = -1;
        }
    }

    t = latestTime;

    // The point of contact.
    const float tolerance = 1e-06f;
    int i, j;
    float x[3], y[3], thisAlong, boxAlong, denominator, partial;
    NiPoint3 offsetAtContact;
    const NiPoint3& thisVelocity = m_pRoot->GetVelocity();
    const NiPoint3& boxVelocity = box.m_pRoot->GetVelocity();

    switch (axis)
    {
    case kAxisThis0:
    case kAxisThis1:
    case kAxisThis2:
    {
        // A face of this box: the touching corner of the other box.
        i = axis - 1;
        for (j = 0; j < 3; ++j)
        {
            if (C[i][j] > 0.0f)
            {
                y[j] = -direction * boxExtent[j];
            }
            else if (C[i][j] < 0.0f)
            {
                y[j] = direction * boxExtent[j];
            }
            else
            {
                y[j] = 0.0f;
            }
        }
        p = box.m_wCenter + t * boxVelocity + y[0] * boxAxis[0] + y[1] * boxAxis[1] + y[2] * boxAxis[2];
        break;
    }
    case kAxisBox0:
    case kAxisBox1:
    case kAxisBox2:
    {
        // A face of the other box: the touching corner of this box.
        j = axis - 4;
        for (i = 0; i < 3; ++i)
        {
            if (C[i][j] > 0.0f)
            {
                x[i] = direction * thisExtent[i];
            }
            else if (C[i][j] < 0.0f)
            {
                x[i] = -direction * thisExtent[i];
            }
            else
            {
                x[i] = 0.0f;
            }
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge00:
    {
        if (C[2][0] > 0.0f)
        {
            x[1] = -direction * thisExtent[1];
        }
        else if (C[2][0] < 0.0f)
        {
            x[1] = direction * thisExtent[1];
        }
        else
        {
            x[1] = 0.0f;
        }
        if (C[1][0] > 0.0f)
        {
            x[2] = direction * thisExtent[2];
        }
        else if (C[1][0] < 0.0f)
        {
            x[2] = -direction * thisExtent[2];
        }
        else
        {
            x[2] = 0.0f;
        }
        if (C[0][2] > 0.0f)
        {
            y[1] = -direction * boxExtent[1];
        }
        else if (C[0][2] < 0.0f)
        {
            y[1] = direction * boxExtent[1];
        }
        else
        {
            y[1] = 0.0f;
        }
        if (C[0][1] > 0.0f)
        {
            y[2] = direction * boxExtent[2];
        }
        else if (C[0][1] < 0.0f)
        {
            y[2] = -direction * boxExtent[2];
        }
        else
        {
            y[2] = 0.0f;
        }
        denominator = 1.0f - C[0][0] * C[0][0];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[0] * offsetAtContact;
            boxAlong = boxAxis[0] * offsetAtContact;
            partial = C[1][0] * x[1] + C[2][0] * x[2] - boxAlong;
            x[0] = (thisAlong + C[0][0] * partial + C[0][1] * y[1] + C[0][2] * y[2]) / denominator;
        }
        else
        {
            x[0] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge01:
    {
        if (C[2][1] > 0.0f)
        {
            x[1] = -direction * thisExtent[1];
        }
        else if (C[2][1] < 0.0f)
        {
            x[1] = direction * thisExtent[1];
        }
        else
        {
            x[1] = 0.0f;
        }
        if (C[1][1] > 0.0f)
        {
            x[2] = direction * thisExtent[2];
        }
        else if (C[1][1] < 0.0f)
        {
            x[2] = -direction * thisExtent[2];
        }
        else
        {
            x[2] = 0.0f;
        }
        if (C[0][2] > 0.0f)
        {
            y[0] = direction * boxExtent[0];
        }
        else if (C[0][2] < 0.0f)
        {
            y[0] = -direction * boxExtent[0];
        }
        else
        {
            y[0] = 0.0f;
        }
        if (C[0][0] > 0.0f)
        {
            y[2] = -direction * boxExtent[2];
        }
        else if (C[0][0] < 0.0f)
        {
            y[2] = direction * boxExtent[2];
        }
        else
        {
            y[2] = 0.0f;
        }
        denominator = 1.0f - C[0][1] * C[0][1];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[0] * offsetAtContact;
            boxAlong = boxAxis[1] * offsetAtContact;
            partial = C[1][1] * x[1] + C[2][1] * x[2] - boxAlong;
            x[0] = (thisAlong + C[0][1] * partial + C[0][0] * y[0] + C[0][2] * y[2]) / denominator;
        }
        else
        {
            x[0] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge02:
    {
        if (C[2][2] > 0.0f)
        {
            x[1] = -direction * thisExtent[1];
        }
        else if (C[2][2] < 0.0f)
        {
            x[1] = direction * thisExtent[1];
        }
        else
        {
            x[1] = 0.0f;
        }
        if (C[1][2] > 0.0f)
        {
            x[2] = direction * thisExtent[2];
        }
        else if (C[1][2] < 0.0f)
        {
            x[2] = -direction * thisExtent[2];
        }
        else
        {
            x[2] = 0.0f;
        }
        if (C[0][1] > 0.0f)
        {
            y[0] = -direction * boxExtent[0];
        }
        else if (C[0][1] < 0.0f)
        {
            y[0] = direction * boxExtent[0];
        }
        else
        {
            y[0] = 0.0f;
        }
        if (C[0][0] > 0.0f)
        {
            y[1] = direction * boxExtent[1];
        }
        else if (C[0][0] < 0.0f)
        {
            y[1] = -direction * boxExtent[1];
        }
        else
        {
            y[1] = 0.0f;
        }
        denominator = 1.0f - C[0][2] * C[0][2];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[0] * offsetAtContact;
            boxAlong = boxAxis[2] * offsetAtContact;
            partial = C[1][2] * x[1] + C[2][2] * x[2] - boxAlong;
            x[0] = (thisAlong + C[0][2] * partial + C[0][0] * y[0] + C[0][1] * y[1]) / denominator;
        }
        else
        {
            x[0] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge10:
    {
        if (C[2][0] > 0.0f)
        {
            x[0] = direction * thisExtent[0];
        }
        else if (C[2][0] < 0.0f)
        {
            x[0] = -direction * thisExtent[0];
        }
        else
        {
            x[0] = 0.0f;
        }
        if (C[0][0] > 0.0f)
        {
            x[2] = -direction * thisExtent[2];
        }
        else if (C[0][0] < 0.0f)
        {
            x[2] = direction * thisExtent[2];
        }
        else
        {
            x[2] = 0.0f;
        }
        if (C[1][2] > 0.0f)
        {
            y[1] = -direction * boxExtent[1];
        }
        else if (C[1][2] < 0.0f)
        {
            y[1] = direction * boxExtent[1];
        }
        else
        {
            y[1] = 0.0f;
        }
        if (C[1][1] > 0.0f)
        {
            y[2] = direction * boxExtent[2];
        }
        else if (C[1][1] < 0.0f)
        {
            y[2] = -direction * boxExtent[2];
        }
        else
        {
            y[2] = 0.0f;
        }
        denominator = 1.0f - C[1][0] * C[1][0];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[1] * offsetAtContact;
            boxAlong = boxAxis[0] * offsetAtContact;
            partial = C[0][0] * x[0] + C[2][0] * x[2] - boxAlong;
            x[1] = (thisAlong + C[1][0] * partial + C[1][1] * y[1] + C[1][2] * y[2]) / denominator;
        }
        else
        {
            x[1] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge11:
    {
        if (C[2][1] > 0.0f)
        {
            x[0] = direction * thisExtent[0];
        }
        else if (C[2][1] < 0.0f)
        {
            x[0] = -direction * thisExtent[0];
        }
        else
        {
            x[0] = 0.0f;
        }
        if (C[0][1] > 0.0f)
        {
            x[2] = -direction * thisExtent[2];
        }
        else if (C[0][1] < 0.0f)
        {
            x[2] = direction * thisExtent[2];
        }
        else
        {
            x[2] = 0.0f;
        }
        if (C[1][2] > 0.0f)
        {
            y[0] = direction * boxExtent[0];
        }
        else if (C[1][2] < 0.0f)
        {
            y[0] = -direction * boxExtent[0];
        }
        else
        {
            y[0] = 0.0f;
        }
        if (C[1][0] > 0.0f)
        {
            y[2] = -direction * boxExtent[2];
        }
        else if (C[1][0] < 0.0f)
        {
            y[2] = direction * boxExtent[2];
        }
        else
        {
            y[2] = 0.0f;
        }
        denominator = 1.0f - C[1][1] * C[1][1];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[1] * offsetAtContact;
            boxAlong = boxAxis[1] * offsetAtContact;
            partial = C[0][1] * x[0] + C[2][1] * x[2] - boxAlong;
            x[1] = (thisAlong + C[1][1] * partial + C[1][0] * y[0] + C[1][2] * y[2]) / denominator;
        }
        else
        {
            x[1] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge12:
    {
        if (C[2][2] > 0.0f)
        {
            x[0] = direction * thisExtent[0];
        }
        else if (C[2][2] < 0.0f)
        {
            x[0] = -direction * thisExtent[0];
        }
        else
        {
            x[0] = 0.0f;
        }
        if (C[0][2] > 0.0f)
        {
            x[2] = -direction * thisExtent[2];
        }
        else if (C[0][2] < 0.0f)
        {
            x[2] = direction * thisExtent[2];
        }
        else
        {
            x[2] = 0.0f;
        }
        if (C[1][1] > 0.0f)
        {
            y[0] = -direction * boxExtent[0];
        }
        else if (C[1][1] < 0.0f)
        {
            y[0] = direction * boxExtent[0];
        }
        else
        {
            y[0] = 0.0f;
        }
        if (C[1][0] > 0.0f)
        {
            y[1] = direction * boxExtent[1];
        }
        else if (C[1][0] < 0.0f)
        {
            y[1] = -direction * boxExtent[1];
        }
        else
        {
            y[1] = 0.0f;
        }
        denominator = 1.0f - C[1][2] * C[1][2];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[1] * offsetAtContact;
            boxAlong = boxAxis[2] * offsetAtContact;
            partial = C[0][2] * x[0] + C[2][2] * x[2] - boxAlong;
            x[1] = (thisAlong + C[1][2] * partial + C[1][0] * y[0] + C[1][1] * y[1]) / denominator;
        }
        else
        {
            x[1] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge20:
    {
        if (C[1][0] > 0.0f)
        {
            x[0] = -direction * thisExtent[0];
        }
        else if (C[1][0] < 0.0f)
        {
            x[0] = direction * thisExtent[0];
        }
        else
        {
            x[0] = 0.0f;
        }
        if (C[0][0] > 0.0f)
        {
            x[1] = direction * thisExtent[1];
        }
        else if (C[0][0] < 0.0f)
        {
            x[1] = -direction * thisExtent[1];
        }
        else
        {
            x[1] = 0.0f;
        }
        if (C[2][2] > 0.0f)
        {
            y[1] = -direction * boxExtent[1];
        }
        else if (C[2][2] < 0.0f)
        {
            y[1] = direction * boxExtent[1];
        }
        else
        {
            y[1] = 0.0f;
        }
        if (C[2][1] > 0.0f)
        {
            y[2] = direction * boxExtent[2];
        }
        else if (C[2][1] < 0.0f)
        {
            y[2] = -direction * boxExtent[2];
        }
        else
        {
            y[2] = 0.0f;
        }
        denominator = 1.0f - C[2][0] * C[2][0];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[2] * offsetAtContact;
            boxAlong = boxAxis[0] * offsetAtContact;
            partial = C[0][0] * x[0] + C[1][0] * x[1] - boxAlong;
            x[2] = (thisAlong + C[2][0] * partial + C[2][1] * y[1] + C[2][2] * y[2]) / denominator;
        }
        else
        {
            x[2] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge21:
    {
        if (C[1][1] > 0.0f)
        {
            x[0] = -direction * thisExtent[0];
        }
        else if (C[1][1] < 0.0f)
        {
            x[0] = direction * thisExtent[0];
        }
        else
        {
            x[0] = 0.0f;
        }
        if (C[0][1] > 0.0f)
        {
            x[1] = direction * thisExtent[1];
        }
        else if (C[0][1] < 0.0f)
        {
            x[1] = -direction * thisExtent[1];
        }
        else
        {
            x[1] = 0.0f;
        }
        if (C[2][2] > 0.0f)
        {
            y[0] = direction * boxExtent[0];
        }
        else if (C[2][2] < 0.0f)
        {
            y[0] = -direction * boxExtent[0];
        }
        else
        {
            y[0] = 0.0f;
        }
        if (C[2][0] > 0.0f)
        {
            y[2] = -direction * boxExtent[2];
        }
        else if (C[2][0] < 0.0f)
        {
            y[2] = direction * boxExtent[2];
        }
        else
        {
            y[2] = 0.0f;
        }
        denominator = 1.0f - C[2][1] * C[2][1];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[2] * offsetAtContact;
            boxAlong = boxAxis[1] * offsetAtContact;
            partial = C[0][1] * x[0] + C[1][1] * x[1] - boxAlong;
            x[2] = (thisAlong + C[2][1] * partial + C[2][0] * y[0] + C[2][2] * y[2]) / denominator;
        }
        else
        {
            x[2] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge22:
    {
        if (C[1][2] > 0.0f)
        {
            x[0] = -direction * thisExtent[0];
        }
        else if (C[1][2] < 0.0f)
        {
            x[0] = direction * thisExtent[0];
        }
        else
        {
            x[0] = 0.0f;
        }
        if (C[0][2] > 0.0f)
        {
            x[1] = direction * thisExtent[1];
        }
        else if (C[0][2] < 0.0f)
        {
            x[1] = -direction * thisExtent[1];
        }
        else
        {
            x[1] = 0.0f;
        }
        if (C[2][1] > 0.0f)
        {
            y[0] = -direction * boxExtent[0];
        }
        else if (C[2][1] < 0.0f)
        {
            y[0] = direction * boxExtent[0];
        }
        else
        {
            y[0] = 0.0f;
        }
        if (C[2][0] > 0.0f)
        {
            y[1] = direction * boxExtent[1];
        }
        else if (C[2][0] < 0.0f)
        {
            y[1] = -direction * boxExtent[1];
        }
        else
        {
            y[1] = 0.0f;
        }
        denominator = 1.0f - C[2][2] * C[2][2];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[2] * offsetAtContact;
            boxAlong = boxAxis[2] * offsetAtContact;
            partial = C[0][2] * x[0] + C[1][2] * x[1] - boxAlong;
            x[2] = (thisAlong + C[2][2] * partial + C[2][0] * y[0] + C[2][1] * y[1]) / denominator;
        }
        else
        {
            x[2] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    }

    return 1;
}
}   // namespace f4m_141c093f0
