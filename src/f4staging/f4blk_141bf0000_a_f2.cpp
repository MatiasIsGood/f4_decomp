// src/f4staging/f4blk_141bf0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bfa050
namespace f4m_141bfa050 {
struct ContactVector {
    float x, y, z;

    ContactVector() {}
    ContactVector(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
    ContactVector &operator=(const ContactVector &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    ContactVector operator+(const ContactVector &b) const {
        ContactVector v;
        v.x = x + b.x;
        v.y = y + b.y;
        v.z = z + b.z;
        return v;
    }
    ContactVector operator-(const ContactVector &b) const {
        ContactVector v;
        v.x = x - b.x;
        v.y = y - b.y;
        v.z = z - b.z;
        return v;
    }
    ContactVector operator*(float s) const {
        ContactVector v;
        v.x = x * s;
        v.y = y * s;
        v.z = z * s;
        return v;
    }
    ContactVector cross(const ContactVector &b) const {
        return ContactVector(y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x);
    }
    float dot(const ContactVector &b) const { return x * b.x + y * b.y + z * b.z; }
};

struct TriangleContactQuery {
    const ContactVector *firstVertices[3], *firstVelocity, *secondVertices[3], *secondVelocity;
    ContactVector displacement, relativeVelocity, motionAxis;
    float motionProjection;
    ContactVector edgeAxes[4];
    float axisProjections[6][3];
    ContactVector firstEdge, secondEdge, normal, sideAxes[3];
    float normalSquared, faceProjections[20];
    ContactVector otherEdges[2], separatingAxis, otherSideAxes[3];
    float otherNormalSquared, edgeProjection[2], otherFaceProjections[18];
    int contactSide;
    float intervals[6];
    int vertexIndices[6];
    float duration, time;
    ContactVector point;
};

extern float DAT_14384a150;

void FUN_141bfa050(TriangleContactQuery *q, const ContactVector &start, const ContactVector &end) {
    ContactVector relativeOffset = q->relativeVelocity * q->time - *q->firstVertices[0];
    ContactVector startOffset = start + relativeOffset;
    float u = -q->normal.dot(q->secondEdge.cross(startOffset));
    if (u >= 0.0f) {
        float v = q->normal.dot(q->firstEdge.cross(startOffset));
        if (v >= 0.0f && u + v <= q->normalSquared) {
            q->point = start + *q->secondVelocity * q->time;
            return;
        }
    }
    ContactVector endOffset = end + relativeOffset;
    u = -q->normal.dot(q->secondEdge.cross(endOffset));
    if (u >= 0.0f) {
        float v = q->normal.dot(q->firstEdge.cross(endOffset));
        if (v >= 0.0f && u + v <= q->normalSquared) {
            q->point = end + *q->secondVelocity * q->time;
            return;
        }
    }
    if (q->edgeProjection[0] > DAT_14384a150) {
        float p = startOffset.dot(q->separatingAxis);
        if (p >= 0.0f && p <= q->edgeProjection[0]) {
            q->point = *q->firstVertices[0] + *q->firstVelocity * q->time +
                       q->firstEdge * (p / q->edgeProjection[0]);
            return;
        }
    } else if (q->edgeProjection[0] < -DAT_14384a150) {
        float p = startOffset.dot(q->separatingAxis);
        if (q->edgeProjection[0] <= p && p <= 0.0f) {
            q->point = *q->firstVertices[0] + *q->firstVelocity * q->time +
                       q->firstEdge * (p / q->edgeProjection[0]);
            return;
        }
    }
    if (q->edgeProjection[1] > DAT_14384a150) {
        float p = startOffset.dot(q->separatingAxis);
        if (p >= 0.0f && p <= q->edgeProjection[1]) {
            q->point = *q->firstVertices[0] + *q->firstVelocity * q->time +
                       q->secondEdge * (p / q->edgeProjection[1]);
            return;
        }
    } else if (q->edgeProjection[1] < -DAT_14384a150) {
        float p = startOffset.dot(q->separatingAxis);
        if (q->edgeProjection[1] <= p && p <= 0.0f) {
            q->point = *q->firstVertices[0] + *q->firstVelocity * q->time +
                       q->secondEdge * (p / q->edgeProjection[1]);
            return;
        }
    }
    q->point = *q->firstVertices[0] + *q->firstVelocity * q->time;
}
}   // namespace f4m_141bfa050
