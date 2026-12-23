// src/f4staging/f4blk_141bf0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x141bf4ac0
namespace f4m_141bf4ac0 {
struct Vec3_141bf4ac0
{
    float x;    
    float y;    
    float z;    
};

struct Tracker_141bf4ac0
{
    uint8_t  unk000[0x218];
    uint32_t unk218;    
    uint8_t  unk21c[0xc];    
    Vec3_141bf4ac0 unk228;    
    Vec3_141bf4ac0 unk234;    
    Vec3_141bf4ac0 unk240;    
    float    unk24c;    
    float    unk250;    
};

bool FUN_141bf4ac0(Tracker_141bf4ac0* tracker, uint32_t id, Vec3_141bf4ac0* a, Vec3_141bf4ac0* b,
                   Vec3_141bf4ac0* c, Vec3_141bf4ac0* d, float deltaTime)
{
    float zA = a->z;
    float zC = c->x;

    if (zC > zA)
    {
        float reach = deltaTime * tracker->unk24c + zC;
        if (reach > zA)
            return false;

        float t = (zA - zC) / deltaTime;
        if (t > tracker->unk250)
        {
            tracker->unk218 = id;
            tracker->unk250 = t;
            memcpy_s(&tracker->unk21c, 0xc, a, 0xc);
            memcpy_s(&tracker->unk234, 0xc, b, 0xc);
            memcpy_s(&tracker->unk228, 0xc, c, 0xc);
            memcpy_s(&tracker->unk240, 0xc, d, 0xc);
        }
        return true;
    }

    float zC2 = c->z;
    float zA2 = a->x;
    if (zC2 >= zA2)
        return true;

    float reach = deltaTime * tracker->unk24c + zC2;
    if (reach >= zA2)
    {
        float t = (zA2 - zC2) / deltaTime;
        if (t > tracker->unk250)
        {
            tracker->unk218 = id;
            tracker->unk250 = t;
            memcpy_s(&tracker->unk21c, 0xc, a, 0xc);
            memcpy_s(&tracker->unk234, 0xc, b, 0xc);
            memcpy_s(&tracker->unk228, 0xc, c, 0xc);
            memcpy_s(&tracker->unk240, 0xc, d, 0xc);
        }
        return true;
    }

    return false;
}
}   // namespace f4m_141bf4ac0

// @f4 0x141bf4bf0
namespace f4m_141bf4bf0 {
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

struct TriangleTest {
    unsigned char boxState[64];
    Point3 displacement;
    Point3 velocity;
    unsigned char triangleState[136];
    Point3 edge0, edge1;
    Point3 normal;
    unsigned char axisData[40];
    float projectedEdge0, projectedEdge1, projectedEdge2;
    float projectedBase, projectedVelocity;
    unsigned char intervalData[60];
    Point3 otherEdge0, otherEdge1;
    unsigned char motionData[184];
    float duration;
};

bool FUN_141bf4bf0(TriangleTest* query)
{
    Point3 normal = query->edge0.Cross(query->edge1);
    query->normal = normal;
    query->projectedEdge0 = normal.Dot(query->otherEdge0);
    query->projectedEdge1 = query->normal.Dot(query->otherEdge1);
    query->projectedBase = query->normal.Dot(query->displacement);
    query->projectedVelocity = query->normal.Dot(query->velocity);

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
    if (low > 0.0f) {
        if (low + query->duration * query->projectedVelocity > 0.0f)
            return false;
    } else if (!(high >= 0.0f)) {
        if (!(high + query->duration * query->projectedVelocity >= 0.0f))
            return false;
    }
    return true;
}
}   // namespace f4m_141bf4bf0

// @f4 0x141bf4e00
namespace f4m_141bf4e00 {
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

// NiTriIntersect, as TestM reads it: the relative motion, the first triangle's edges, the pair of edges whose
// cross product is the test axis, that axis, and the projections onto it.
struct SweptTriangleEdgeQuery {
    unsigned char initialState[0x40];
    Point3 displacement, velocity;              // 0x40, 0x4c
    unsigned char firstTriangleState[0x88];
    Point3 edge0, edge1;                        // 0xe0, 0xec
    unsigned char secondTriangleState[0x84];
    Point3 edgeA, edgeB;                        // 0x17c, 0x188
    Point3 axis;                                // 0x194
    unsigned char axisState[0x28];
    float projectedEdge0, projectedEdge1;       // 0x1c8, 0x1cc
    float projectionPad;
    float projectedBase;                        // 0x1d4
    float projectedVelocity;                    // 0x1d8
    unsigned char intervalState[0x70];
    float duration;                             // 0x24c
};

// src: PC_PDB_2019 0x141bf4e00 (NiTriIntersect::TestM; the TestMxF1 sibling 0x141bf5bc0 also subtracts an extent)
bool FUN_141bf4e00(SweptTriangleEdgeQuery* query)
{
    Point3 normal = query->edgeA.Cross(query->edgeB);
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
    float nearEnd = query->projectedBase;
    if (nearEnd > high) {
        if (nearEnd + query->duration * query->projectedVelocity > high)
            return false;
    } else if (!(query->projectedBase >= low)) {
        if (!(query->projectedBase + query->duration * query->projectedVelocity >= low))
            return false;
    }
    return true;
}
}   // namespace f4m_141bf4e00
