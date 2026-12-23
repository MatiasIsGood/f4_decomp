// src/f4staging/f4blk_141bf0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bf5830
namespace f4m_141bf5830 {
struct SweepTest
{
    uint8_t unk00[0x9c];
    float startX;
    uint8_t unkA0[0x8];
    float endX;
    uint8_t unkAC[0x8];
    float deltaX;
    uint8_t unkB8[0x8];
    float startY;
    uint8_t unkC4[0x8];
    float endY;
    uint8_t unkD0[0x8];
    float deltaY;
    uint8_t unkDC[0x54];
    float extent;
    uint8_t unk134[0x9c];
    float width;
    uint8_t unk1D4[0x78];
    float time;

    bool FUN_141bf5830();
};

bool SweepTest::FUN_141bf5830()
{
    deltaX = endX - startX;
    deltaY = endY - startY;
    float low;
    float high;
    if (extent >= 0.0f)
    {
        low = 0.0f;
        high = extent;
    }
    else
    {
        low = extent;
        high = 0.0f;
    }
    float first = deltaX;
    float second = deltaX - width;
    float nearest;
    float farthest;
    if (second >= first)
    {
        nearest = first;
        farthest = second;
    }
    else
    {
        nearest = second;
        farthest = first;
    }
    if (nearest > high)
    {
        if (deltaY * time + nearest > high)
            return false;
    }
    else if (!(farthest >= low))
    {
        if (!(deltaY * time + farthest >= low))
            return false;
    }
    return true;
}
}   // namespace f4m_141bf5830

// @f4 0x141bf5970
namespace f4m_141bf5970 {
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

struct SweptTriangleSideQuery {
    unsigned char initialState[0x40];
    Point3 displacement, velocity;
    unsigned char firstTriangleState[0x88];
    Point3 edge0, edge1;
    unsigned char secondTriangleState[0x84];
    Point3 otherEdge0, otherEdge1;
    Point3 faceNormal;
    Point3 sideAxes[3];
    float extent;
    float axisProducts[5];
    float projectedBase;
    float otherBaseProjections[2];
    float projectedVelocity;
    float otherVelocityProjections[2];
    float projectedEdge0, projectedEdge1;
    float otherProjections[2];
    unsigned char intervalState[0x48];
    float duration;
};

bool FUN_141bf5970(SweptTriangleSideQuery* query)
{
    query->extent = query->faceNormal.Dot(query->faceNormal);
    Point3 normal = query->faceNormal.Cross(query->otherEdge0);
    query->sideAxes[0] = normal;
    query->projectedEdge0 = normal.Dot(query->edge0);
    query->projectedEdge1 = query->sideAxes[0].Dot(query->edge1);
    query->projectedBase = query->sideAxes[0].Dot(query->displacement);
    query->projectedVelocity = query->sideAxes[0].Dot(query->velocity);

    float a = 0.0f;
    float b = query->projectedEdge0;
    float c = query->projectedEdge1;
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
    float nearEnd = query->projectedBase;
    float farEnd = nearEnd + query->extent;
    if (nearEnd > high) {
        if (nearEnd + query->duration * query->projectedVelocity > high)
            return false;
    } else if (!(farEnd >= low)) {
        if (!(farEnd + query->duration * query->projectedVelocity >= low))
            return false;
    }
    return true;
}
}   // namespace f4m_141bf5970

// @f4 0x141bf5bc0
namespace f4m_141bf5bc0 {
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

struct SweptTriangleFaceQuery {
    unsigned char initialState[0x40];
    Point3 displacement, velocity;
    unsigned char firstTriangleState[0x88];
    Point3 edge0, edge1;
    unsigned char secondTriangleState[0x90];
    Point3 otherEdge0, otherEdge1;
    unsigned char otherEdgeState[0x0c];
    Point3 axis;
    unsigned char axisState[0x0c];
    float extent;
    unsigned char projectionState[0x18];
    float projectedBase;
    float otherBaseProjections[2];
    float projectedVelocity;
    float otherVelocityProjections[2];
    float triangleState[2];
    float projectedEdge0, projectedEdge1;
    unsigned char intervalState[0x44];
    float duration;
};

bool FUN_141bf5bc0(SweptTriangleFaceQuery* query)
{
    Point3 normal = query->otherEdge1.Cross(query->otherEdge0);
    query->axis = normal;
    query->projectedEdge0 = normal.Dot(query->edge0);
    query->projectedEdge1 = query->axis.Dot(query->edge1);
    query->projectedBase = query->axis.Dot(query->displacement);
    query->projectedVelocity = query->axis.Dot(query->velocity);

    float a = 0.0f;
    float b = query->projectedEdge0;
    float c = query->projectedEdge1;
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
    float nearEnd = query->projectedBase - query->extent;
    if (nearEnd > high) {
        if (nearEnd + query->duration * query->projectedVelocity > high)
            return false;
    } else if (!(query->projectedBase >= low)) {
        if (!(query->projectedBase + query->duration * query->projectedVelocity >= low))
            return false;
    }
    return true;
}
}   // namespace f4m_141bf5bc0

// @f4 0x141bf5eb0
namespace f4m_141bf5eb0 {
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

struct TriangleFirstSideTest {
    unsigned char boxState[0x40];
    Point3 displacement, velocity;
    unsigned char triangleState[0x88];
    Point3 edge0, edge1, normal, sideAxes[3];
    float extent;
    unsigned char axisProjections[0x14];
    float projectedBase, otherBaseProjections[2];
    float projectedVelocity, otherVelocityProjections[2];
    float projectedEdge0, projectedEdge1;
    unsigned char otherSideProjections[0x1c];
    Point3 otherEdge0, otherEdge1;
    unsigned char motionData[0xb8];
    float duration;
};

bool FUN_141bf5eb0(TriangleFirstSideTest* query)
{
    query->extent = query->normal.Dot(query->normal);
    Point3 normal = query->normal.Cross(query->edge0);
    query->sideAxes[0] = normal;
    query->projectedEdge0 = normal.Dot(query->otherEdge0);
    query->projectedEdge1 = query->sideAxes[0].Dot(query->otherEdge1);
    query->projectedBase = query->sideAxes[0].Dot(query->displacement);
    query->projectedVelocity = query->sideAxes[0].Dot(query->velocity);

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
    if (low > query->extent) {
        if (low + query->duration * query->projectedVelocity > query->extent)
            return false;
    } else if (!(high >= 0.0f)) {
        if (!(high + query->duration * query->projectedVelocity >= 0.0f))
            return false;
    }
    return true;
}
}   // namespace f4m_141bf5eb0
