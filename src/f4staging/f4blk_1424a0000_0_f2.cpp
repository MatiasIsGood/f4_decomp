// src/f4staging/f4blk_1424a0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <float.h>

// @f4 0x1424a07f0
namespace f4m_1424a07f0 {
struct Vec3 { float x, y, z; };
void FUN_1424c55a0(Vec3* a, Vec3* b, Vec3* c, float* t, Vec3* out);

bool FUN_1424a07f0(Vec3* a, Vec3* b, Vec3* c, Vec3* closest, float* distance, float* t)
{
    FUN_1424c55a0(a, b, c, t, closest);
    float dx = a->x - closest->x;
    float dy = a->y - closest->y;
    float dz = a->z - closest->z;
    float d2 = dx*dx;
    d2 += dy*dy;
    d2 += dz*dz;
    *distance = sqrtf(d2);
    return true;
}
}   // namespace f4m_1424a07f0

// @f4 0x1424a0c20
namespace f4m_1424a0c20 {
struct CurveVector
{
    float x, y, z;

    CurveVector()
    {
    }
    CurveVector(const CurveVector &other) : x(other.x), y(other.y), z(other.z)
    {
    }

    CurveVector &operator=(const CurveVector &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern const CurveVector DAT_145c08da0;
extern const float DAT_142c52e94;
extern const CurveVector DAT_1438487e0;

struct HermiteSegment;
void FUN_1400dce30(HermiteSegment &, const CurveVector &, const CurveVector &, const CurveVector &,
                   const CurveVector &, bool);
struct HermiteSegment
{
    CurveVector cubic, quadratic, linear, origin, displacement;
    float inversePlanarLengthSquared;
    HermiteSegment()
        : cubic(DAT_145c08da0), quadratic(DAT_145c08da0), linear(DAT_145c08da0), origin(DAT_145c08da0),
          displacement(DAT_145c08da0), inversePlanarLengthSquared(FLT_MAX)
    {
    }
};

struct CurveKnot
{
    CurveVector position;
    unsigned char knotData[44];
    CurveVector tangent;
    float parameter;
};
struct CurvePath
{
    unsigned char pathData[0x90];
    CurveKnot *knots;
    unsigned capacity;
    unsigned allocationState;
    unsigned count;
};

typedef bool (*CurveTest)(void*, const CurveVector&, const CurveVector&, CurveVector&, float&, float&);
void FUN_1424a0f20(const HermiteSegment*, CurveTest, void*, float, unsigned, float&, CurveVector&, float&);

void FUN_1424a0c20(const CurvePath* path, CurveTest test, CurveVector& query, float start,
                   float& parameter, CurveVector& point)
{
    unsigned count = path->count;
    unsigned initial = static_cast<unsigned>(start);
    if (initial + 1 < count) {
        unsigned key = initial;
        float local = start - static_cast<float>(key);
        float bestParameter = 0.0f;
        CurveVector bestPoint = DAT_1438487e0;
        float bestDistance = FLT_MAX;
        bool searching = true;
        for (; key + 1 < count && searching; ++key) {
            HermiteSegment segment;
            const CurveKnot& a = path->knots[key];
            const CurveKnot& b = path->knots[key + 1];
            FUN_1400dce30(segment, a.position, a.tangent, b.position, b.tangent, false);
            float fraction = 0.0f;
            float distance = 0.0f;
            CurveVector hit;
            FUN_1424a0f20(&segment, test, &query, local, 10, fraction, hit, distance);
            if (distance <= bestDistance) {
                bestDistance = distance;
                bestParameter = static_cast<float>(key) + fraction;
                if (bestParameter > static_cast<float>(count - 1))
                    bestParameter = static_cast<float>(count - 1);
                else if (bestParameter < 0.0f)
                    bestParameter = 0.0f;
                bestPoint = hit;
                searching = distance >= DAT_142c52e94;
            }
            local = 0.0f;
        }
        parameter = bestParameter;
        point = bestPoint;
    } else if (count) {
        parameter = static_cast<float>(count - 1);
        point = path->knots[count - 1].position;
    } else {
        parameter = 0.0f;
        point = query;
    }
}
}   // namespace f4m_1424a0c20

// @f4 0x1424a0f20
namespace f4m_1424a0f20 {
struct CurvePoint {
    float x, y, z;
    CurvePoint() {}
    CurvePoint(float a, float b, float c) : x(a), y(b), z(c) {}
    CurvePoint operator+(const CurvePoint &p) const { return CurvePoint(x + p.x, y + p.y, z + p.z); }
    CurvePoint operator*(float f) const { return CurvePoint(x * f, y * f, z * f); }

    CurvePoint(const CurvePoint &p) : x(p.x), y(p.y), z(p.z) {}
    CurvePoint &operator=(const CurvePoint &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
struct CubicPath {
    CurvePoint cubic, quadratic, linear, origin;
    CurvePoint plane;
    float inverseNormal;

    void evaluate(float t, CurvePoint &point) const {
        point = ((cubic * t + quadratic) * t + linear) * t;
        if (inverseNormal != FLT_MAX)
            point.z = (point.x * plane.x + point.y * plane.y) * plane.z * inverseNormal;
        point.x += origin.x;
        point.y += origin.y;
        point.z += origin.z;
    }
};
extern void FUN_1406c7e70(const CubicPath *, float, CurvePoint &);
typedef bool (*CurveTest)(void *, const CurvePoint &, const CurvePoint &, CurvePoint &, float &, float &);

void FUN_1424a0f20(const CubicPath *path, CurveTest test, void *context, float start,
                   unsigned segments, float &parameter, CurvePoint &point, float &distance) {
    float bestParameter = -1.0f;
    float bestDistance = FLT_MAX;
    CurvePoint bestPoint = path->origin;
    if (segments < 1) segments = 1;
    else if (segments > 1000) segments = 1000;
    float step = 1.0f / segments;
    unsigned first = static_cast<unsigned>(start / step);
    CurvePoint previous;
    FUN_1406c7e70(path, start, previous);
    float nextT = (first + 1.0f) * step;
    float span = nextT - start;
    for (unsigned i = first; i < segments; ++i) {
        CurvePoint next;
        path->evaluate(nextT, next);
        CurvePoint hit = previous;
        float fraction = 0.0f, hitDistance = 0.0f;
        if (test(context, previous, next, hit, hitDistance, fraction) && hitDistance <= bestDistance) {
            bestDistance = hitDistance;
            bestParameter = start + fraction * span;
            if (bestParameter > 1.0f) bestParameter = 1.0f;
            else if (bestParameter < 0.0f) bestParameter = 0.0f;
            bestPoint = hit;
        }
        previous = next;
        start = nextT;
        span = step;
        nextT += step;
        if (nextT > 1.0f) nextT = 1.0f;
        else if (nextT < 0.0f) nextT = 0.0f;
    }
    parameter = bestParameter;
    point = bestPoint;
    distance = bestDistance;
}
}   // namespace f4m_1424a0f20
