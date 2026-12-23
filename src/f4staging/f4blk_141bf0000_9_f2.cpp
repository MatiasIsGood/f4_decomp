// src/f4staging/f4blk_141bf0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141bf9680
namespace f4m_141bf9680 {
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
        return ContactVector(x - b.x, y - b.y, z - b.z);
    }
    ContactVector operator*(float s) const {
        ContactVector v;
        v.x = x * s;
        v.y = y * s;
        v.z = z * s;
        return v;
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

// src: reasoned from the swept triangle edge-contact calculation
void FindSweptEdgeContact(TriangleContactQuery* q, const ContactVector& firstStart, const ContactVector& firstEnd,
                          const ContactVector& secondStart, const ContactVector& secondEnd)
{
    ContactVector edge = firstEnd - firstStart;
    ContactVector offset = q->relativeVelocity * q->time;
    ContactVector delta = (secondStart + offset) - firstStart;
    float denominator = q->separatingAxis.dot(edge);
    if (fabsf(denominator) > DAT_14384a150) {
        float t = q->separatingAxis.dot(delta) / denominator;
        q->point = (firstStart + *q->firstVelocity * q->time) + edge * t;
    } else {
        ContactVector endDelta = (secondEnd + offset) - firstEnd;
        float first = edge.dot(delta);
        float second = edge.dot(endDelta);
        if (first <= second) {
            if (first >= 0.0f)
                q->point = secondStart + *q->secondVelocity * q->time;
            else
                q->point = firstStart + *q->firstVelocity * q->time;
        } else {
            if (second >= 0.0f)
                q->point = secondEnd + *q->secondVelocity * q->time;
            else
                q->point = firstStart + *q->firstVelocity * q->time;
        }
    }
}
}   // namespace f4m_141bf9680

// @f4 0x141bf9a20
namespace f4m_141bf9a20 {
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

struct SweptTriangleContact {
    const ContactVector *firstVertices[3];
    const ContactVector *firstVelocity;
    const ContactVector *secondVertices[3];
    const ContactVector *secondVelocity;
    ContactVector displacement, relativeVelocity;
    unsigned char axes[0xa0];
    ContactVector separatingAxis;
    unsigned char projections[0x28];
    float edgeProjection[2];
    unsigned char remainingProjections[0x48];
    ContactVector firstEdge, secondEdge, normal;
    unsigned char sideAxes[0x24];
    float normalSquared;
    unsigned char intervalState[0x88];
    float time;
    ContactVector point;
};

extern float DAT_14384a150;

void FUN_141bf9a20(SweptTriangleContact *q, const ContactVector &a, const ContactVector &b) {
    ContactVector origin = *q->secondVertices[0] + q->relativeVelocity * q->time;
    ContactVector d = a - origin;
    float u = -q->normal.dot(q->secondEdge.cross(d));
    if (u >= 0.0f) {
        float v = q->normal.dot(q->firstEdge.cross(d));
        if (v >= 0.0f && u + v <= q->normalSquared) {
            q->point = a + *q->firstVelocity * q->time;
            return;
        }
    }
    ContactVector e = b - origin;
    u = -q->normal.dot(q->secondEdge.cross(e));
    if (u >= 0.0f) {
        float v = q->normal.dot(q->firstEdge.cross(e));
        if (v >= 0.0f && u + v <= q->normalSquared) {
            q->point = b + *q->firstVelocity * q->time;
            return;
        }
    }
    if (q->edgeProjection[0] > DAT_14384a150) {
        float p = d.dot(q->separatingAxis);
        if (p >= 0.0f && p <= q->edgeProjection[0]) {
            q->point = *q->secondVertices[0] + *q->secondVelocity * q->time +
                       q->firstEdge * (p / q->edgeProjection[0]);
            return;
        }
    } else if (q->edgeProjection[0] < -DAT_14384a150) {
        float p = d.dot(q->separatingAxis);
        if (q->edgeProjection[0] <= p && p <= 0.0f) {
            q->point = *q->secondVertices[0] + *q->secondVelocity * q->time +
                       q->firstEdge * (p / q->edgeProjection[0]);
            return;
        }
    }
    if (q->edgeProjection[1] > DAT_14384a150) {
        float p = d.dot(q->separatingAxis);
        if (p >= 0.0f && p <= q->edgeProjection[1]) {
            q->point = *q->secondVertices[0] + *q->secondVelocity * q->time +
                       q->secondEdge * (p / q->edgeProjection[1]);
            return;
        }
    } else if (q->edgeProjection[1] < -DAT_14384a150) {
        float p = d.dot(q->separatingAxis);
        if (q->edgeProjection[1] <= p && p <= 0.0f) {
            q->point = *q->secondVertices[0] + *q->secondVelocity * q->time +
                       q->secondEdge * (p / q->edgeProjection[1]);
            return;
        }
    }
    q->point = *q->secondVertices[0] + *q->secondVelocity * q->time;
}
}   // namespace f4m_141bf9a20
