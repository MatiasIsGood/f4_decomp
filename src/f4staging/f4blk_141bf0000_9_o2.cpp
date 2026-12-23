// src/f4staging/f4blk_141bf0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141bf9050
namespace f4m_141bf9050 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestFirstTriangleNormalCrossEdge1(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->otherFirstSideAxes[0] = sweep->firstNormal.cross(sweep->otherFirstEdge);
    sweep->otherFirstEdgeDeltas[1] = sweep->otherFirstSideAxes[0].dot(sweep->secondEdge);
    sweep->otherFirstEdgeDeltas[2] = sweep->otherFirstSideAxes[0].dot(sweep->otherSecondEdge);
    stationary[1] = stationary[2] = 0;
    fixedOrder[0] = 1;
    fixedOrder[1] = 0;
    fixedOrder[2] = 2;
    stationary[0] = -sweep->firstNormalSquared;
    sweep->otherFirstOrigins[0] = sweep->otherFirstSideAxes[0].dot(sweep->displacement);
    sweep->otherFirstSpeeds[0] = sweep->otherFirstSideAxes[0].dot(sweep->relativeVelocity);
    const float a = sweep->otherFirstOrigins[0];
    const float b = a + sweep->otherFirstEdgeDeltas[1];
    const float c = a + sweep->otherFirstEdgeDeltas[2];
    sortProjections(a, b, c, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->otherFirstSpeeds[0] > stationary[2])
            return false;
        const float distance = -moving[0];
        const float time = distance / sweep->otherFirstSpeeds[0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x1000, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->otherFirstSpeeds[0] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->otherFirstSpeeds[0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x1000, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace f4m_141bf9050

// @f4 0x141bf93e0
namespace f4m_141bf93e0 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestFirstTriangleNormalCrossEdge2(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->otherFirstEdgeDeltas[4] = sweep->otherFirstEdgeDeltas[1] - sweep->firstEdgeDelta;
    sweep->otherFirstEdgeDeltas[5] = sweep->otherFirstEdgeDeltas[2] - sweep->secondEdgeDelta;
    sweep->otherFirstOrigins[1] = sweep->otherFirstOrigins[0] - sweep->firstOrigin;
    sweep->otherFirstSpeeds[1] = sweep->otherFirstSpeeds[0] - sweep->firstSpeed;
    stationary[1] = stationary[0] = -sweep->firstNormalSquared;
    stationary[2] = 0.0f;
    fixedOrder[0] = 1;
    fixedOrder[1] = 2;
    fixedOrder[2] = 0;
    const float c = sweep->otherFirstOrigins[1] + sweep->otherFirstEdgeDeltas[5];
    const float b = sweep->otherFirstOrigins[1] + sweep->otherFirstEdgeDeltas[4];
    sortProjections(sweep->otherFirstOrigins[1], b, c, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->otherFirstSpeeds[1] > stationary[2])
            return false;
        const float distance = -moving[0];
        const float time = distance / sweep->otherFirstSpeeds[1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x2000, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->otherFirstSpeeds[1] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->otherFirstSpeeds[1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x2000, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace f4m_141bf93e0
