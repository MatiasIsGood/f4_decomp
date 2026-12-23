// src/f4staging/f4blk_141bf0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141bf80c0
namespace f4m_141bf80c0 {
struct TriangleSweep {
    float geometry[44];
    float positionStart, positionEnd, positionDelta;
    float edgeProjections[6];
    float speedStart, speedEnd, speedDelta;
    float projectedAxes[21];
    float firstExtent;
    float edgeProducts[38];
    float secondExtent;
    float axisProducts[17];
    unsigned int contactAxis;
    float firstProjection[3], secondProjection[3];
    int firstOrder[3], secondOrder[3];
    float duration, contactTime;
};

static inline void sortProjection(float a, float b, float c, float* projection, int* order)
{
    if (b <= c) {
        if (a <= b) {
            projection[0] = a;
            projection[1] = b;
            projection[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            projection[0] = b;
            projection[1] = a;
            projection[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            projection[0] = b;
            projection[1] = c;
            projection[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            projection[0] = a;
            projection[1] = c;
            projection[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            projection[0] = c;
            projection[1] = a;
            projection[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            projection[0] = c;
            projection[1] = b;
            projection[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

static inline void saveProjections(TriangleSweep* sweep, const float (&first)[3],
                                   const int (&firstOrder)[3], const float (&second)[3],
                                   const int (&secondOrder)[3])
{
    sweep->contactAxis = 0x400;
    memcpy_s(sweep->firstProjection, sizeof(first), first, sizeof(first));
    memcpy_s(sweep->firstOrder, sizeof(firstOrder), firstOrder, sizeof(firstOrder));
    memcpy_s(sweep->secondProjection, sizeof(second), second, sizeof(second));
    memcpy_s(sweep->secondOrder, sizeof(secondOrder), secondOrder, sizeof(secondOrder));
}

bool FUN_141bf80c0(TriangleSweep* sweep)
{
    sweep->positionDelta = sweep->positionEnd - sweep->positionStart;
    sweep->speedDelta = sweep->speedEnd - sweep->speedStart;
    float first[3], second[3];
    int firstOrder[3], secondOrder[3];
    sortProjection(0.0f, sweep->firstExtent, sweep->firstExtent, first, firstOrder);
    const float base = sweep->positionDelta;
    const float other = base - sweep->secondExtent;
    if (base <= other) {
        second[0] = base;
        second[1] = other;
        second[2] = other;
        secondOrder[0] = 0;
        secondOrder[1] = 1;
        secondOrder[2] = 2;
    } else {
        second[0] = other;
        second[1] = other;
        second[2] = base;
        secondOrder[0] = 1;
        secondOrder[1] = 2;
        secondOrder[2] = 0;
    }
    if (second[0] > first[2]) {
        if (second[0] + sweep->duration * sweep->speedDelta > first[2])
            return false;
        const float time = (first[2] - second[0]) / sweep->speedDelta;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            saveProjections(sweep, first, firstOrder, second, secondOrder);
        }
    } else if (!(second[2] >= first[0])) {
        if (!(second[2] + sweep->duration * sweep->speedDelta >= first[0]))
            return false;
        const float time = (first[0] - second[2]) / sweep->speedDelta;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            saveProjections(sweep, first, firstOrder, second, secondOrder);
        }
    }
    return true;
}
}   // namespace f4m_141bf80c0

// @f4 0x141bf82e0
namespace f4m_141bf82e0 {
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
bool TestSecondTriangleNormalCrossEdge0(TriangleSweep* sweep) {
    float movingValues[3];
    int movingIndices[3];
    float fixedValues[3];
    int fixedIndices[3];
    sweep->secondNormalSquared = sweep->secondNormal.dot(sweep->secondNormal);
    sweep->secondSideAxis = sweep->secondNormal.cross(sweep->secondEdge);
    sweep->thirdEdgeDelta = sweep->secondSideAxis.dot(sweep->firstEdge);
    sweep->fourthEdgeDelta = sweep->secondSideAxis.dot(sweep->otherFirstEdge);
    movingIndices[0] = 0;
    movingIndices[1] = 1;
    movingIndices[2] = 2;
    sweep->secondOrigin = sweep->secondSideAxis.dot(sweep->displacement);
    sweep->secondSpeed = sweep->secondSideAxis.dot(sweep->relativeVelocity);
    movingValues[0] = sweep->secondOrigin;
    movingValues[1] = sweep->secondOrigin;
    movingValues[2] = sweep->secondOrigin + sweep->secondNormalSquared;
    const float a = 0.0f;
    const float b = sweep->thirdEdgeDelta;
    const float c = sweep->fourthEdgeDelta;
    sortProjections(a, b, c, fixedValues, fixedIndices);
    if (movingValues[0] > fixedValues[2]) {
        if (movingValues[0] + sweep->duration * sweep->secondSpeed > fixedValues[2])
            return false;
        const float time = (fixedValues[2] - movingValues[0]) / sweep->secondSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x4000, fixedValues, fixedIndices, movingValues, movingIndices);
        }
    } else if (!(movingValues[2] >= fixedValues[0])) {
        if (!(movingValues[2] + sweep->duration * sweep->secondSpeed >= fixedValues[0]))
            return false;
        const float distance = fixedValues[0] - movingValues[2];
        const float time = distance / sweep->secondSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x4000, fixedValues, fixedIndices, movingValues, movingIndices);
        }
    }
    return true;
}
}   // namespace f4m_141bf82e0

// @f4 0x141bf86a0
namespace f4m_141bf86a0 {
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

bool FUN_141bf86a0(TriangleSweep* sweep) {
    float movingValues[3];
    int movingIndices[3];
    float fixedValues[3];
    int fixedIndices[3];
    sweep->otherSecondSideAxes[0] = sweep->secondNormal.cross(sweep->otherSecondEdge);
    sweep->otherSecondEdgeDeltas[1] = sweep->otherSecondSideAxes[0].dot(sweep->firstEdge);
    sweep->otherSecondEdgeDeltas[2] = sweep->otherSecondSideAxes[0].dot(sweep->otherFirstEdge);
    movingIndices[0] = 1;
    movingIndices[1] = 0;
    movingIndices[2] = 2;
    sweep->otherSecondOrigins[0] = sweep->otherSecondSideAxes[0].dot(sweep->displacement);
    sweep->otherSecondSpeeds[0] = sweep->otherSecondSideAxes[0].dot(sweep->relativeVelocity);
    movingValues[0] = sweep->otherSecondOrigins[0] - sweep->secondNormalSquared;
    movingValues[1] = sweep->otherSecondOrigins[0];
    movingValues[2] = sweep->otherSecondOrigins[0];
    const float a = 0.0f;
    const float b = sweep->otherSecondEdgeDeltas[1];
    const float c = sweep->otherSecondEdgeDeltas[2];
    sortProjections(a, b, c, fixedValues, fixedIndices);
    if (movingValues[0] > fixedValues[2]) {
        if (movingValues[0] + sweep->duration * sweep->otherSecondSpeeds[0] > fixedValues[2])
            return false;
        const float time = (fixedValues[2] - movingValues[0]) / sweep->otherSecondSpeeds[0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x8000, fixedValues, fixedIndices, movingValues, movingIndices);
        }
    } else if (!(movingValues[2] >= fixedValues[0])) {
        if (!(movingValues[2] + sweep->duration * sweep->otherSecondSpeeds[0] >= fixedValues[0]))
            return false;
        const float distance = fixedValues[0] - movingValues[2];
        const float time = distance / sweep->otherSecondSpeeds[0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x8000, fixedValues, fixedIndices, movingValues, movingIndices);
        }
    }
    return true;
}
}   // namespace f4m_141bf86a0

// @f4 0x141bf8a20
namespace f4m_141bf8a20 {
struct Vector3 {
  float x, y, z;
};

static inline void sortProjections(float a, float b, float c,
                                   float (&moving)[3], int (&order)[3]) {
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
  const Vector3 *firstVertices[3];
  const Vector3 *firstVelocity;
  const Vector3 *secondVertices[3];
  const Vector3 *secondVelocity;
  Vector3 displacement, relativeVelocity, motionAxis;
  float motionProjection;
  Vector3 edgeAxes[4];
  float axisProjections[6][3];
  Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis,
      otherFirstSideAxes[2];
  float firstNormalSquared, firstFaceProjections[5];
  float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
  float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
  Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis,
      otherSecondSideAxes[2];
  float secondNormalSquared, secondFaceProjections[5];
  float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
  float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
  unsigned contact;
  float stationaryProjection[3], movingProjection[3];
  int stationaryOrder[3], movingOrder[3];
  float duration, contactTime;

  void recordContact(unsigned side, const float (&stationary)[3],
                     const int (&fixedOrder)[3], const float (&moving)[3],
                     const int (&order)[3]) {
    contact = side;
    memcpy_s(stationaryProjection, sizeof(stationary), stationary,
             sizeof(stationary));
    memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder,
             sizeof(fixedOrder));
    memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
    memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
  }
};

// src: adjacent second-triangle tests and the third edge projection
bool TestSecondTriangleNormalCrossEdge2(TriangleSweep *sweep) {
  float movingValues[3];
  int movingIndices[3];
  float fixedValues[3];
  int fixedIndices[3];
  sweep->otherSecondEdgeDeltas[4] =
      sweep->otherSecondEdgeDeltas[1] - sweep->thirdEdgeDelta;
  sweep->otherSecondEdgeDeltas[5] =
      sweep->otherSecondEdgeDeltas[2] - sweep->fourthEdgeDelta;
  sweep->otherSecondOrigins[1] =
      sweep->otherSecondOrigins[0] - sweep->secondOrigin;
  sweep->otherSecondSpeeds[1] =
      sweep->otherSecondSpeeds[0] - sweep->secondSpeed;
  movingValues[1] = movingValues[0] =
      sweep->otherSecondOrigins[1] - sweep->secondNormalSquared;
  movingValues[2] = sweep->otherSecondOrigins[1];
  movingIndices[0] = 1;
  movingIndices[1] = 2;
  movingIndices[2] = 0;
  const float a = 0.0f;
  const float b = sweep->otherSecondEdgeDeltas[4];
  const float c = sweep->otherSecondEdgeDeltas[5];
  sortProjections(a, b, c, fixedValues, fixedIndices);
  if (movingValues[0] > fixedValues[2]) {
    if (movingValues[0] + sweep->duration * sweep->otherSecondSpeeds[1] >
        fixedValues[2])
      return false;
    const float time =
        (fixedValues[2] - movingValues[0]) / sweep->otherSecondSpeeds[1];
    if (time > sweep->contactTime) {
      sweep->contactTime = time;
      sweep->recordContact(0x10000, fixedValues, fixedIndices, movingValues,
                           movingIndices);
    }
  } else if (!(movingValues[2] >= fixedValues[0])) {
    if (!(movingValues[2] + sweep->duration * sweep->otherSecondSpeeds[1] >=
          fixedValues[0]))
      return false;
    const float distance = fixedValues[0] - movingValues[2];
    const float time = distance / sweep->otherSecondSpeeds[1];
    if (time > sweep->contactTime) {
      sweep->contactTime = time;
      sweep->recordContact(0x10000, fixedValues, fixedIndices, movingValues,
                           movingIndices);
    }
  }
  return true;
}
}   // namespace f4m_141bf8a20

// @f4 0x141bf8c90
namespace f4m_141bf8c90 {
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
bool TestFirstTriangleNormalCrossEdge0(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->firstNormalSquared = sweep->firstNormal.dot(sweep->firstNormal);
    sweep->firstSideAxis = sweep->firstNormal.cross(sweep->firstEdge);
    sweep->firstEdgeDelta = sweep->firstSideAxis.dot(sweep->secondEdge);
    sweep->secondEdgeDelta = sweep->firstSideAxis.dot(sweep->otherSecondEdge);
    stationary[0] = stationary[1] = 0;
    fixedOrder[0] = 0;
    fixedOrder[1] = 1;
    fixedOrder[2] = 2;
    stationary[2] = sweep->firstNormalSquared;
    sweep->firstOrigin = sweep->firstSideAxis.dot(sweep->displacement);
    sweep->firstSpeed = sweep->firstSideAxis.dot(sweep->relativeVelocity);
    const float a = sweep->firstOrigin;
    const float b = a + sweep->firstEdgeDelta;
    const float c = a + sweep->secondEdgeDelta;
    sortProjections(a, b, c, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->firstSpeed > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->firstSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x800, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->firstSpeed >= stationary[0]))
            return false;
        const float distance = -moving[2];
        const float time = distance / sweep->firstSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x800, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace f4m_141bf8c90
