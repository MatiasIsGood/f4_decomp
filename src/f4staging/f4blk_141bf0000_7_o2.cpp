// src/f4staging/f4blk_141bf0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141bf7330
namespace f4m_141bf7330 {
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
        } else if (c >= a) {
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
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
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

// src: REASONED from the separating axis of the second edge of one triangle and first edge of the other
bool TestSecondEdgeAgainstFirstEdgeContact(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->edgeAxes[2] = sweep->otherFirstEdge.cross(sweep->secondEdge);
    sweep->axisOrigins[1][0] = sweep->edgeAxes[2].dot(sweep->displacement);
    sweep->axisSpeeds[1][0] = sweep->edgeAxes[2].dot(sweep->relativeVelocity);
    const float delta = sweep->firstFaceEdgeDelta;
    if (!(delta > 0.0f)) {
        if (0.0f <= delta) {
            stationary[0] = 0.0f;
            stationary[1] = delta;
            stationary[2] = 0.0f;
            fixedOrder[0] = 0;
            fixedOrder[1] = 1;
            fixedOrder[2] = 2;
        } else {
            stationary[0] = delta;
            stationary[1] = 0.0f;
            stationary[2] = 0.0f;
            fixedOrder[0] = 1;
            fixedOrder[1] = 0;
            fixedOrder[2] = 2;
        }
    } else {
        stationary[0] = 0.0f;
        stationary[1] = 0.0f;
        stationary[2] = delta;
        fixedOrder[0] = 0;
        fixedOrder[1] = 2;
        fixedOrder[2] = 1;
    }
    const float& origin = sweep->axisOrigins[1][0];
    sortProjections(origin, origin, origin + sweep->secondFaceProjections[1], moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->axisSpeeds[1][0] > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->axisSpeeds[1][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x20, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->axisSpeeds[1][0] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->axisSpeeds[1][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x20, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace f4m_141bf7330

// @f4 0x141bf7650
namespace f4m_141bf7650 {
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
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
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

// src: REASONED from the separating axis of the two second edges
bool TestSecondEdgePairContact(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->edgeAxes[3] = sweep->otherFirstEdge.cross(sweep->otherSecondEdge);
    sweep->axisOrigins[1][1] = sweep->edgeAxes[3].dot(sweep->displacement);
    sweep->axisSpeeds[1][1] = sweep->edgeAxes[3].dot(sweep->relativeVelocity);
    const float delta = sweep->firstFaceOtherEdgeDelta;
    if (!(delta > 0.0f)) {
        if (0.0f <= delta) {
            stationary[0] = 0.0f;
            stationary[1] = delta;
            stationary[2] = 0.0f;
            fixedOrder[0] = 0;
            fixedOrder[1] = 1;
            fixedOrder[2] = 2;
        } else {
            stationary[0] = delta;
            stationary[1] = 0.0f;
            stationary[2] = 0.0f;
            fixedOrder[0] = 1;
            fixedOrder[1] = 0;
            fixedOrder[2] = 2;
        }
    } else {
        stationary[0] = 0.0f;
        stationary[1] = 0.0f;
        stationary[2] = delta;
        fixedOrder[0] = 0;
        fixedOrder[1] = 2;
        fixedOrder[2] = 1;
    }
    float origin = sweep->axisOrigins[1][1];
    sortProjections(origin, origin - sweep->secondFaceProjections[1], origin, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->axisSpeeds[1][1] > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->axisSpeeds[1][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x40, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->axisSpeeds[1][1] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->axisSpeeds[1][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x40, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace f4m_141bf7650

// @f4 0x141bf7ba0
namespace f4m_141bf7ba0 {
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
        } else if (c >= a) {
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
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceFirstEdge, secondFaceOtherEdge, secondFaceThirdEdge, secondFaceOrigin, secondFaceSpeed;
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

// src: REASONED from the projected third edge of the first triangle against the first edge of the second triangle
bool TestThirdEdgeAgainstFirstEdgeContact(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->axisOrigins[2][0] = sweep->axisOrigins[1][0] - sweep->axisOrigins[0][0];
    sweep->axisSpeeds[2][0] = sweep->axisSpeeds[1][0] - sweep->axisSpeeds[0][0];
    sweep->secondFaceThirdEdge = sweep->secondFaceOtherEdge - sweep->secondFaceFirstEdge;
    const float origin = sweep->axisOrigins[2][0];
    sortProjections(0.0f, sweep->firstFaceEdgeDelta, sweep->firstFaceEdgeDelta, stationary, fixedOrder);
    sortProjections(origin, origin, sweep->secondFaceThirdEdge + origin, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->axisSpeeds[2][0] > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->axisSpeeds[2][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x100, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->axisSpeeds[2][0] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->axisSpeeds[2][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x100, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace f4m_141bf7ba0

// @f4 0x141bf7e20
namespace f4m_141bf7e20 {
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
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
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

// src: REASONED from the projected third edge of the first triangle against the second edge of the second triangle
bool TestThirdEdgeAgainstSecondEdgeContact(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->axisOrigins[2][1] = sweep->axisOrigins[1][1] - sweep->axisOrigins[0][1];
    sweep->axisSpeeds[2][1] = sweep->axisSpeeds[1][1] - sweep->axisSpeeds[0][1];
    sortProjections(0.0f, sweep->firstFaceOtherEdgeDelta, sweep->firstFaceOtherEdgeDelta, stationary, fixedOrder);
    float origin = sweep->axisOrigins[2][1];
    sortProjections(origin, origin - sweep->secondFaceProjections[2], origin, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->axisSpeeds[2][1] > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->axisSpeeds[2][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x200, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->axisSpeeds[2][1] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->axisSpeeds[2][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x200, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace f4m_141bf7e20
