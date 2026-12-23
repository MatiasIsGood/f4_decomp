// src/f4staging/f4blk_141c00000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c08120
namespace f4m_141c08120 {
// src: PDB 1.10.155 (function name, parameter name)
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// src: PDB 1.10.155 (members, operators, Dot, Cross)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    float operator*(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }

    NiPoint3 Cross(const NiPoint3& other) const
    {
        return NiPoint3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
};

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

// src: PC_PDB_2019 0x141c08120 (class and function name)
// src: PDB 1.10.155 (members, parameter name)
class NiOBBox
{
public:
    int TestIntersection(const NiOBBox& box);

    uint8_t unknown000[0x3c];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// Do two oriented boxes touch at any time during the root's time step? Each box moves with its root's velocity.
// Returns 0 as soon as one axis separates them over the whole step, 1 when none does.
int NiOBBox::TestIntersection(const NiOBBox& box)
{
    const NiPoint3* thisAxis = m_wBasis;
    const NiPoint3* boxAxis = box.m_wBasis;
    const float* thisExtent = m_wExtent;
    const float* boxExtent = box.m_wExtent;

    NiPoint3 centerOffset = box.m_wCenter - m_wCenter;
    NiPoint3 relativeVelocity = box.m_pRoot->GetVelocity() - m_pRoot->GetVelocity();
    float deltaTime = m_pRoot->GetDeltaTime();

    // Kept for the edge-pair axes: the dot product of every pair of axes, and the offset of the centres along
    // this box's axes at the start and at the end of the step.
    float axisDot[3][3];
    float startOffset[3];
    float endOffset[3];

    // This box's first axis.
    axisDot[0][0] = thisAxis[0] * boxAxis[0];
    axisDot[0][1] = thisAxis[0] * boxAxis[1];
    axisDot[0][2] = thisAxis[0] * boxAxis[2];
    startOffset[0] = thisAxis[0] * centerOffset;
    endOffset[0] = startOffset[0] + deltaTime * (thisAxis[0] * relativeVelocity);
    float thisRadius = NiAbs(thisExtent[0]);
    float boxRadius = NiAbs(boxExtent[0] * axisDot[0][0]) + NiAbs(boxExtent[1] * axisDot[0][1]) +
        NiAbs(boxExtent[2] * axisDot[0][2]);
    float reach = thisRadius + boxRadius;
    if ((startOffset[0] > reach && endOffset[0] > reach) || (startOffset[0] < -reach && endOffset[0] < -reach))
        return 0;

    // This box's second axis.
    axisDot[1][0] = thisAxis[1] * boxAxis[0];
    axisDot[1][1] = thisAxis[1] * boxAxis[1];
    axisDot[1][2] = thisAxis[1] * boxAxis[2];
    startOffset[1] = thisAxis[1] * centerOffset;
    endOffset[1] = startOffset[1] + deltaTime * (thisAxis[1] * relativeVelocity);
    thisRadius = NiAbs(thisExtent[1]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[1][0]) + NiAbs(boxExtent[1] * axisDot[1][1]) +
        NiAbs(boxExtent[2] * axisDot[1][2]);
    reach = thisRadius + boxRadius;
    if ((startOffset[1] > reach && endOffset[1] > reach) || (startOffset[1] < -reach && endOffset[1] < -reach))
        return 0;

    // This box's third axis.
    axisDot[2][0] = thisAxis[2] * boxAxis[0];
    axisDot[2][1] = thisAxis[2] * boxAxis[1];
    axisDot[2][2] = thisAxis[2] * boxAxis[2];
    startOffset[2] = thisAxis[2] * centerOffset;
    endOffset[2] = startOffset[2] + deltaTime * (thisAxis[2] * relativeVelocity);
    thisRadius = NiAbs(thisExtent[2]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[2][0]) + NiAbs(boxExtent[1] * axisDot[2][1]) +
        NiAbs(boxExtent[2] * axisDot[2][2]);
    reach = thisRadius + boxRadius;
    if ((startOffset[2] > reach && endOffset[2] > reach) || (startOffset[2] < -reach && endOffset[2] < -reach))
        return 0;

    // The other box's first axis.
    thisRadius = NiAbs(thisExtent[0] * axisDot[0][0]) + NiAbs(thisExtent[1] * axisDot[1][0]) +
        NiAbs(thisExtent[2] * axisDot[2][0]);
    boxRadius = NiAbs(boxExtent[0]);
    reach = thisRadius + boxRadius;
    float startDistance = boxAxis[0] * centerOffset;
    float endDistance = startDistance + deltaTime * (boxAxis[0] * relativeVelocity);
    if ((startDistance > reach && endDistance > reach) || (startDistance < -reach && endDistance < -reach))
        return 0;

    // The other box's second axis.
    thisRadius = NiAbs(thisExtent[0] * axisDot[0][1]) + NiAbs(thisExtent[1] * axisDot[1][1]) +
        NiAbs(thisExtent[2] * axisDot[2][1]);
    boxRadius = NiAbs(boxExtent[1]);
    reach = thisRadius + boxRadius;
    startDistance = boxAxis[1] * centerOffset;
    endDistance = startDistance + deltaTime * (boxAxis[1] * relativeVelocity);
    if ((startDistance > reach && endDistance > reach) || (startDistance < -reach && endDistance < -reach))
        return 0;

    // The other box's third axis.
    thisRadius = NiAbs(thisExtent[0] * axisDot[0][2]) + NiAbs(thisExtent[1] * axisDot[1][2]) +
        NiAbs(thisExtent[2] * axisDot[2][2]);
    boxRadius = NiAbs(boxExtent[2]);
    reach = thisRadius + boxRadius;
    startDistance = boxAxis[2] * centerOffset;
    endDistance = startDistance + deltaTime * (boxAxis[2] * relativeVelocity);
    if ((startDistance > reach && endDistance > reach) || (startDistance < -reach && endDistance < -reach))
        return 0;

    // The nine cross products of one axis from each box. The end distance is only worked out when the start
    // distance is already outside.
    // First axis of this box with the first axis of the other.
    thisRadius = NiAbs(thisExtent[1] * axisDot[2][0]) + NiAbs(thisExtent[2] * axisDot[1][0]);
    boxRadius = NiAbs(boxExtent[1] * axisDot[0][2]) + NiAbs(boxExtent[2] * axisDot[0][1]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[2] * axisDot[1][0] - startOffset[1] * axisDot[2][0];
    if (startDistance > reach)
    {
        endDistance = endOffset[2] * axisDot[1][0] - endOffset[1] * axisDot[2][0];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[2] * axisDot[1][0] - endOffset[1] * axisDot[2][0];
        if (endDistance < -reach)
            return 0;
    }

    // First with second.
    thisRadius = NiAbs(thisExtent[1] * axisDot[2][1]) + NiAbs(thisExtent[2] * axisDot[1][1]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[0][2]) + NiAbs(boxExtent[2] * axisDot[0][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[2] * axisDot[1][1] - startOffset[1] * axisDot[2][1];
    if (startDistance > reach)
    {
        endDistance = endOffset[2] * axisDot[1][1] - endOffset[1] * axisDot[2][1];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[2] * axisDot[1][1] - endOffset[1] * axisDot[2][1];
        if (endDistance < -reach)
            return 0;
    }

    // First with third.
    thisRadius = NiAbs(thisExtent[1] * axisDot[2][2]) + NiAbs(thisExtent[2] * axisDot[1][2]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[0][1]) + NiAbs(boxExtent[1] * axisDot[0][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[2] * axisDot[1][2] - startOffset[1] * axisDot[2][2];
    if (startDistance > reach)
    {
        endDistance = endOffset[2] * axisDot[1][2] - endOffset[1] * axisDot[2][2];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[2] * axisDot[1][2] - endOffset[1] * axisDot[2][2];
        if (endDistance < -reach)
            return 0;
    }

    // Second with first.
    thisRadius = NiAbs(thisExtent[0] * axisDot[2][0]) + NiAbs(thisExtent[2] * axisDot[0][0]);
    boxRadius = NiAbs(boxExtent[1] * axisDot[1][2]) + NiAbs(boxExtent[2] * axisDot[1][1]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[0] * axisDot[2][0] - startOffset[2] * axisDot[0][0];
    if (startDistance > reach)
    {
        endDistance = endOffset[0] * axisDot[2][0] - endOffset[2] * axisDot[0][0];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[0] * axisDot[2][0] - endOffset[2] * axisDot[0][0];
        if (endDistance < -reach)
            return 0;
    }

    // Second with second.
    thisRadius = NiAbs(thisExtent[0] * axisDot[2][1]) + NiAbs(thisExtent[2] * axisDot[0][1]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[1][2]) + NiAbs(boxExtent[2] * axisDot[1][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[0] * axisDot[2][1] - startOffset[2] * axisDot[0][1];
    if (startDistance > reach)
    {
        endDistance = endOffset[0] * axisDot[2][1] - endOffset[2] * axisDot[0][1];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[0] * axisDot[2][1] - endOffset[2] * axisDot[0][1];
        if (endDistance < -reach)
            return 0;
    }

    // Second with third.
    thisRadius = NiAbs(thisExtent[0] * axisDot[2][2]) + NiAbs(thisExtent[2] * axisDot[0][2]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[1][1]) + NiAbs(boxExtent[1] * axisDot[1][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[0] * axisDot[2][2] - startOffset[2] * axisDot[0][2];
    if (startDistance > reach)
    {
        endDistance = endOffset[0] * axisDot[2][2] - endOffset[2] * axisDot[0][2];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[0] * axisDot[2][2] - endOffset[2] * axisDot[0][2];
        if (endDistance < -reach)
            return 0;
    }

    // Third with first.
    thisRadius = NiAbs(thisExtent[0] * axisDot[1][0]) + NiAbs(thisExtent[1] * axisDot[0][0]);
    boxRadius = NiAbs(boxExtent[1] * axisDot[2][2]) + NiAbs(boxExtent[2] * axisDot[2][1]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[1] * axisDot[0][0] - startOffset[0] * axisDot[1][0];
    if (startDistance > reach)
    {
        endDistance = endOffset[1] * axisDot[0][0] - endOffset[0] * axisDot[1][0];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[1] * axisDot[0][0] - endOffset[0] * axisDot[1][0];
        if (endDistance < -reach)
            return 0;
    }

    // Third with second.
    thisRadius = NiAbs(thisExtent[0] * axisDot[1][1]) + NiAbs(thisExtent[1] * axisDot[0][1]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[2][2]) + NiAbs(boxExtent[2] * axisDot[2][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[1] * axisDot[0][1] - startOffset[0] * axisDot[1][1];
    if (startDistance > reach)
    {
        endDistance = endOffset[1] * axisDot[0][1] - endOffset[0] * axisDot[1][1];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[1] * axisDot[0][1] - endOffset[0] * axisDot[1][1];
        if (endDistance < -reach)
            return 0;
    }

    // Third with third.
    thisRadius = NiAbs(thisExtent[0] * axisDot[1][2]) + NiAbs(thisExtent[1] * axisDot[0][2]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[2][1]) + NiAbs(boxExtent[1] * axisDot[2][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[1] * axisDot[0][2] - startOffset[0] * axisDot[1][2];
    if (startDistance > reach)
    {
        endDistance = endOffset[1] * axisDot[0][2] - endOffset[0] * axisDot[1][2];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[1] * axisDot[0][2] - endOffset[0] * axisDot[1][2];
        if (endDistance < -reach)
            return 0;
    }

    // No fixed axis separates the boxes. Seen along the relative motion they can still pass beside each other,
    // so test the six axes made of the velocity crossed with each box axis.
    NiPoint3 velocityCrossOffset = relativeVelocity.Cross(centerOffset);
    float velocityOnThis[3];
    float velocityOnBox[3];

    // The velocity crossed with this box's first axis.
    velocityOnThis[1] = relativeVelocity.Dot(thisAxis[1]);
    velocityOnThis[2] = relativeVelocity.Dot(thisAxis[2]);
    float distance = NiAbs(thisAxis[0].Dot(velocityCrossOffset));
    float thisSpan = thisExtent[1] * NiAbs(velocityOnThis[2]) + thisExtent[2] * NiAbs(velocityOnThis[1]);
    float boxSpan = boxExtent[0] * NiAbs(axisDot[1][0] * velocityOnThis[2] - axisDot[2][0] * velocityOnThis[1]) +
        boxExtent[1] * NiAbs(axisDot[1][1] * velocityOnThis[2] - axisDot[2][1] * velocityOnThis[1]) +
        boxExtent[2] * NiAbs(axisDot[1][2] * velocityOnThis[2] - axisDot[2][2] * velocityOnThis[1]);
    float span = thisSpan + boxSpan;
    if (distance > span)
        return 0;

    // With this box's second axis.
    velocityOnThis[0] = relativeVelocity.Dot(thisAxis[0]);
    distance = NiAbs(thisAxis[1].Dot(velocityCrossOffset));
    thisSpan = thisExtent[2] * NiAbs(velocityOnThis[0]) + thisExtent[0] * NiAbs(velocityOnThis[2]);
    boxSpan = boxExtent[0] * NiAbs(axisDot[2][0] * velocityOnThis[0] - axisDot[0][0] * velocityOnThis[2]) +
        boxExtent[1] * NiAbs(axisDot[2][1] * velocityOnThis[0] - axisDot[0][1] * velocityOnThis[2]) +
        boxExtent[2] * NiAbs(axisDot[2][2] * velocityOnThis[0] - axisDot[0][2] * velocityOnThis[2]);
    span = thisSpan + boxSpan;
    if (distance > span)
        return 0;

    // With this box's third axis.
    distance = NiAbs(thisAxis[2].Dot(velocityCrossOffset));
    thisSpan = thisExtent[0] * NiAbs(velocityOnThis[1]) + thisExtent[1] * NiAbs(velocityOnThis[0]);
    boxSpan = boxExtent[0] * NiAbs(axisDot[0][0] * velocityOnThis[1] - axisDot[1][0] * velocityOnThis[0]) +
        boxExtent[1] * NiAbs(axisDot[0][1] * velocityOnThis[1] - axisDot[1][1] * velocityOnThis[0]) +
        boxExtent[2] * NiAbs(axisDot[0][2] * velocityOnThis[1] - axisDot[1][2] * velocityOnThis[0]);
    span = thisSpan + boxSpan;
    if (distance > span)
        return 0;

    // With the other box's first axis.
    velocityOnBox[1] = relativeVelocity.Dot(boxAxis[1]);
    velocityOnBox[2] = relativeVelocity.Dot(boxAxis[2]);
    distance = NiAbs(boxAxis[0].Dot(velocityCrossOffset));
    thisSpan = thisExtent[0] * NiAbs(axisDot[0][1] * velocityOnBox[2] - axisDot[0][2] * velocityOnBox[1]) +
        thisExtent[1] * NiAbs(axisDot[1][1] * velocityOnBox[2] - axisDot[1][2] * velocityOnBox[1]) +
        thisExtent[2] * NiAbs(axisDot[2][1] * velocityOnBox[2] - axisDot[2][2] * velocityOnBox[1]);
    boxSpan = boxExtent[1] * NiAbs(velocityOnBox[2]) + boxExtent[2] * NiAbs(velocityOnBox[1]);
    span = thisSpan + boxSpan;
    if (distance > span)
        return 0;

    // With the other box's second axis.
    velocityOnBox[0] = relativeVelocity.Dot(boxAxis[0]);
    distance = NiAbs(boxAxis[1].Dot(velocityCrossOffset));
    thisSpan = thisExtent[0] * NiAbs(axisDot[0][2] * velocityOnBox[0] - axisDot[0][0] * velocityOnBox[2]) +
        thisExtent[1] * NiAbs(axisDot[1][2] * velocityOnBox[0] - axisDot[1][0] * velocityOnBox[2]) +
        thisExtent[2] * NiAbs(axisDot[2][2] * velocityOnBox[0] - axisDot[2][0] * velocityOnBox[2]);
    boxSpan = boxExtent[2] * NiAbs(velocityOnBox[0]) + boxExtent[0] * NiAbs(velocityOnBox[2]);
    span = thisSpan + boxSpan;
    if (distance > span)
        return 0;

    // With the other box's third axis.
    distance = NiAbs(boxAxis[2].Dot(velocityCrossOffset));
    thisSpan = thisExtent[0] * NiAbs(axisDot[0][0] * velocityOnBox[1] - axisDot[0][1] * velocityOnBox[0]) +
        thisExtent[1] * NiAbs(axisDot[1][0] * velocityOnBox[1] - axisDot[1][1] * velocityOnBox[0]) +
        thisExtent[2] * NiAbs(axisDot[2][0] * velocityOnBox[1] - axisDot[2][1] * velocityOnBox[0]);
    boxSpan = boxExtent[0] * NiAbs(velocityOnBox[1]) + boxExtent[1] * NiAbs(velocityOnBox[0]);
    span = thisSpan + boxSpan;
    if (distance > span)
        return 0;

    return 1;
}
}   // namespace f4m_141c08120
