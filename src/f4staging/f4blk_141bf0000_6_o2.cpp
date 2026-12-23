// src/f4staging/f4blk_141bf0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x141bf6100
namespace f4m_141bf6100 {
struct Point3 {
    float x, y, z;

    Point3 Cross(const Point3& other) const {
        Point3 product = {y * other.z - z * other.y,
                          z * other.x - x * other.z,
                          x * other.y - y * other.x};
        return product;
    }

    float Dot(const Point3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct TrianglePrismTest {
    unsigned char boxState[0x40];
    Point3 displacement, velocity;
    unsigned char triangleState[0x88];
    Point3 edge0, edge1, normal, sideAxes[3];
    float extent;
    unsigned char axisProjections[0x18];
    float projectedBase, otherBaseProjections[2];
    float projectedVelocity, otherVelocityProjections[2];
    float faceProjections[2];
    float projectedEdge0, projectedEdge1;
    unsigned char otherSideProjections[0x10];
    Point3 otherEdge0, otherEdge1;
    unsigned char motionData[0xb8];
    float duration;
};

bool FUN_141bf6100(TrianglePrismTest* query)
{
    Point3 normal = query->normal.Cross(query->edge1);
    query->sideAxes[1] = normal;
    query->projectedEdge0 = normal.Dot(query->otherEdge0);
    query->projectedEdge1 = query->sideAxes[1].Dot(query->otherEdge1);
    query->projectedBase = query->sideAxes[1].Dot(query->displacement);
    query->projectedVelocity = query->sideAxes[1].Dot(query->velocity);

    float a = query->projectedBase;
    float b = a + query->projectedEdge0;
    float c = a + query->projectedEdge1;
    float low, high;
    if (b <= c) {
        if (a <= b) {
            low = a;
            high = c;
        } else {
            low = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            low = a;
            high = b;
        } else {
            low = c;
            high = a <= b ? b : a;
        }
    }
    float lowerLimit = -query->extent;
    if (low > 0.0f) {
        if (low + query->duration * query->projectedVelocity > 0.0f)
            return false;
    } else if (!(high >= lowerLimit)) {
        if (!(high + query->duration * query->projectedVelocity >= lowerLimit))
            return false;
    }
    return true;
}
}   // namespace f4m_141bf6100

// @f4 0x141bf6320
namespace f4m_141bf6320 {
class NiTriIntersect {
public:
    const NiPoint3* m_apkP[3];
    const NiPoint3& m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3& m_rkV1;
    NiPoint3 m_kD;
    NiPoint3 m_kW;
    NiPoint3 m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 m_kE0xF0;
    NiPoint3 m_kE0xF1;
    NiPoint3 m_kE1xF0;
    NiPoint3 m_kE1xF1;
    float m_fE0xF0dD;
    float m_fE0xF1dD;
    float m_fE0xF2dD;
    float m_fE1xF0dD;
    float m_fE1xF1dD;
    float m_fE1xF2dD;
    float m_fE2xF0dD;
    float m_fE2xF1dD;
    float m_fE2xF2dD;
    float m_fE0xF0dW;
    float m_fE0xF1dW;
    float m_fE0xF2dW;
    float m_fE1xF0dW;
    float m_fE1xF1dW;
    float m_fE1xF2dW;
    float m_fE2xF0dW;
    float m_fE2xF1dW;
    float m_fE2xF2dW;
    NiPoint3 m_kE0;
    NiPoint3 m_kE1;
    NiPoint3 m_kN;
    NiPoint3 m_kNxE0;
    NiPoint3 m_kNxE1;
    NiPoint3 m_kNxE2;
    float m_fNdN;
    float m_fNdF0;
    float m_fNdF1;
    float m_fNdF2;
    float m_fNdD;
    float m_fNdW;
    float m_fNxE0dD;
    float m_fNxE1dD;
    float m_fNxE2dD;
    float m_fNxE0dW;
    float m_fNxE1dW;
    float m_fNxE2dW;
    float m_fNxE0dF0;
    float m_fNxE0dF1;
    float m_fNxE0dF2;
    float m_fNxE1dF0;
    float m_fNxE1dF1;
    float m_fNxE1dF2;
    float m_fNxE2dF0;
    float m_fNxE2dF1;
    float m_fNxE2dF2;
    NiPoint3 m_kF0;
    NiPoint3 m_kF1;
    NiPoint3 m_kM;
    NiPoint3 m_kMxF0;
    NiPoint3 m_kMxF1;
    NiPoint3 m_kMxF2;
    float m_fMdM;
    float m_fMdE0;
    float m_fMdE1;
    float m_fMdE2;
    float m_fMdD;
    float m_fMdW;
    float m_fMxF0dD;
    float m_fMxF1dD;
    float m_fMxF2dD;
    float m_fMxF0dW;
    float m_fMxF1dW;
    float m_fMxF2dW;
    float m_fMxF0dE0;
    float m_fMxF0dE1;
    float m_fMxF0dE2;
    float m_fMxF1dE0;
    float m_fMxF1dE1;
    float m_fMxF1dE2;
    float m_fMxF2dE0;
    float m_fMxF2dE1;
    float m_fMxF2dE2;
    unsigned int m_uiAxis;
    float m_afPSort[3];
    float m_afQSort[3];
    int m_aiPIndex[3];
    int m_aiQIndex[3];
    float m_fTime;
    float m_fIntrTime;
    NiPoint3 m_kIntrPt;
protected:
    bool TestNxE2();
};

// src: PC_PDB_2019 0x141bf6320
bool NiTriIntersect::TestNxE2()
{
    float fW = m_fNxE1dW - m_fNxE0dW;
    float fF0 = m_fNxE1dF0 - m_fNxE0dF0;
    float fF1 = m_fNxE1dF1 - m_fNxE0dF1;
    m_fNxE2dF0 = fF0;
    m_fNxE2dF1 = fF1;
    m_fNxE2dD = m_fNxE1dD - m_fNxE0dD;
    float fD = m_fNxE2dD;
    float fB = fD + fF1;
    float fA = fD + fF0;
    m_fNxE2dW = fW;

    float fMin, fMax;
    if (fB >= fA) {
        if (fA >= fD) {
            fMin = fD;
            fMax = fB;
        } else {
            fMin = fA;
            fMax = (fB >= fD) ? fB : fD;
        }
    } else {
        if (fB >= fD) {
            fMin = fD;
            fMax = fA;
        } else {
            fMin = fB;
            fMax = (fA >= fD) ? fA : fD;
        }
    }

    float fNegNdN = -m_fNdN;
    if (fMin > 0.0f) {
        if (fMin + fW * m_fTime > 0.0f)
            return false;
    } else if (!(fMax >= fNegNdN)) {
        if (!(fMax + fW * m_fTime >= fNegNdN))
            return false;
    }
    return true;
}
}   // namespace f4m_141bf6320

// @f4 0x141bf6410
namespace f4m_141bf6410 {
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

bool FUN_141bf6410(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->firstNormal = sweep->firstEdge.cross(sweep->otherFirstEdge);
    sweep->firstFaceEdgeDelta = sweep->firstNormal.dot(sweep->secondEdge);
    sweep->firstFaceOtherEdgeDelta = sweep->firstNormal.dot(sweep->otherSecondEdge);
    stationary[0] = 0;
    stationary[1] = 0;
    stationary[2] = 0;
    fixedOrder[0] = 0;
    fixedOrder[1] = 1;
    fixedOrder[2] = 2;
    sweep->firstFaceOrigin = sweep->firstNormal.dot(sweep->displacement);
    sweep->firstFaceSpeed = sweep->firstNormal.dot(sweep->relativeVelocity);
    const float a = sweep->firstFaceOrigin;
    const float b = a + sweep->firstFaceEdgeDelta;
    const float c = a + sweep->firstFaceOtherEdgeDelta;
    sortProjections(a, b, c, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->firstFaceSpeed > stationary[2])
            return false;
        const float time = (-moving[0]) / sweep->firstFaceSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(1, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->firstFaceSpeed >= stationary[0]))
            return false;
        const float distance = -moving[2];
        const float time = distance / sweep->firstFaceSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(1, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace f4m_141bf6410

// @f4 0x141bf67a0
namespace f4m_141bf67a0 {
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
    float secondNormalSquared, faceDelta, faceOtherDelta, facePlane, faceOrigin, faceSpeed;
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
bool TestSecondTriangleFaceContact(TriangleSweep* sweep) {
    float movingValues[3];
    int movingIndices[3];
    float fixedValues[3];
    int fixedIndices[3];
    sweep->secondNormal = sweep->secondEdge.cross(sweep->otherSecondEdge);
    sweep->faceDelta = sweep->secondNormal.dot(sweep->firstEdge);
    sweep->faceOtherDelta = sweep->secondNormal.dot(sweep->otherFirstEdge);
    movingIndices[0] = 0;
    movingIndices[1] = 1;
    movingIndices[2] = 2;
    sweep->faceOrigin = sweep->secondNormal.dot(sweep->displacement);
    sweep->faceSpeed = sweep->secondNormal.dot(sweep->relativeVelocity);
    movingValues[0] = sweep->faceOrigin;
    movingValues[1] = sweep->faceOrigin;
    movingValues[2] = sweep->faceOrigin;
    const float a = 0.0f;
    const float b = sweep->faceDelta;
    const float c = sweep->faceOtherDelta;
    sortProjections(a, b, c, fixedValues, fixedIndices);
    if (movingValues[0] > fixedValues[2]) {
        if (movingValues[0] + sweep->duration * sweep->faceSpeed > fixedValues[2])
            return false;
        const float time = (fixedValues[2] - movingValues[0]) / sweep->faceSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(2, fixedValues, fixedIndices, movingValues, movingIndices);
        }
    } else if (!(movingValues[2] >= fixedValues[0])) {
        if (!(movingValues[2] + sweep->duration * sweep->faceSpeed >= fixedValues[0]))
            return false;
        const float distance = fixedValues[0] - movingValues[2];
        const float time = distance / sweep->faceSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(2, fixedValues, fixedIndices, movingValues, movingIndices);
        }
    }
    return true;
}
}   // namespace f4m_141bf67a0

// @f4 0x141bf6b20
namespace f4m_141bf6b20 {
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

// src: REASONED from the separating axis of the first edges of both triangles
bool TestFirstEdgePairContact(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->edgeAxes[0] = sweep->firstEdge.cross(sweep->secondEdge);
    sweep->axisOrigins[0][0] = sweep->edgeAxes[0].dot(sweep->displacement);
    sweep->axisSpeeds[0][0] = sweep->edgeAxes[0].dot(sweep->relativeVelocity);
    sortProjections(0.0f, 0.0f, -sweep->firstFaceEdgeDelta, stationary, fixedOrder);
    const float& origin = sweep->axisOrigins[0][0];
    sortProjections(origin, origin, origin + sweep->secondFaceProjections[0], moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->axisSpeeds[0][0] > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->axisSpeeds[0][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(4, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->axisSpeeds[0][0] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->axisSpeeds[0][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(4, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace f4m_141bf6b20

// @f4 0x141bf6e10
namespace f4m_141bf6e10 {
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

// src: REASONED from the separating axis of the first edge of one triangle and second edge of the other
bool TestFirstEdgeAgainstSecondEdgeContact(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->edgeAxes[1] = sweep->firstEdge.cross(sweep->otherSecondEdge);
    sweep->axisOrigins[0][1] = sweep->edgeAxes[1].dot(sweep->displacement);
    sweep->axisSpeeds[0][1] = sweep->edgeAxes[1].dot(sweep->relativeVelocity);
    sortProjections(0.0f, 0.0f, -sweep->firstFaceOtherEdgeDelta, stationary, fixedOrder);
    float origin = sweep->axisOrigins[0][1];
    sortProjections(origin, origin - sweep->secondFaceProjections[0], origin, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->axisSpeeds[0][1] > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->axisSpeeds[0][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(8, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->axisSpeeds[0][1] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->axisSpeeds[0][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(8, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace f4m_141bf6e10
