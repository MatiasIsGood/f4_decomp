// src/f4staging/f4blk_1424a0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1424a1af0
namespace f4m_1424a1af0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& point) const
    {
        return NiPoint3(x + point.x, y + point.y, z + point.z);
    }

    NiPoint3 operator-(const NiPoint3& point) const
    {
        return NiPoint3(x - point.x, y - point.y, z - point.z);
    }

    float SqrLength() const { return x * x + y * y + z * z; }
    float Length() const { return sqrtf(SqrLength()); }
};

class BSPathingSpline {
public:
    class SqrLengthFromPointFunctor {
    public:
        float operator()(const NiPoint3& point) const { return (point - referencePoint).SqrLength(); }

    private:
        const NiPoint3& referencePoint;
    };

    void Interpolate(float parameter, NiPoint3& point);

    template <class DistanceFunctor>
    bool FindPointOnSpline(DistanceFunctor& distanceTo, float start, float distance, bool forward,
                           float& resultParameter, NiPoint3& resultPoint, float tolerance);

private:
    NiPoint3 cubic;
    NiPoint3 quadratic;
    NiPoint3 linear;
    NiPoint3 origin;
    NiPoint3 displacement;
    float gradeScale;
};

extern const float DAT_14302e828; // Tolerance scale when the endpoints bracket the distance.

static inline float Clamp(float value, float minimum, float maximum)
{
    if (value > maximum) {
        value = maximum;
    } else if (value < minimum) {
        value = minimum;
    }
    return value;
}

// src: PC_PDB_2019 0x1424a1af0
template <>
bool BSPathingSpline::FindPointOnSpline<BSPathingSpline::SqrLengthFromPointFunctor>(
    SqrLengthFromPointFunctor& distanceTo, float start, float distance, bool forward,
    float& resultParameter, NiPoint3& resultPoint, float tolerance)
{
    start = Clamp(start, 0.0f, 1.0f);
    bool found = tolerance >= distance;
    if (found) {
        Interpolate(start, resultPoint);
        resultParameter = start;
    } else {
        const float distanceSquared = distance * distance;
        const float maxDistance = distance + tolerance;
        const float minDistance = distance - tolerance;
        const float maxDistanceSquared = maxDistance * maxDistance;
        const float minDistanceSquared = minDistance * minDistance;
        const float inverseLength = 1.0f / displacement.Length();

        float lower;
        float upper;
        float parameter;
        if (forward) {
            lower = start;
            upper = 1.0f;
            parameter = start + inverseLength * distance * 1.5f;
        } else {
            lower = 0.0f;
            upper = start;
            parameter = start - inverseLength * distance * 1.5f;
        }
        parameter = Clamp(parameter, lower, upper);

        NiPoint3 point;
        float pointDistanceSquared;
        {
            NiPoint3 sample;
            Interpolate(parameter, sample);
            point = sample;
            pointDistanceSquared = distanceTo(point);
        }

        NiPoint3 lowerPoint;
        NiPoint3 upperPoint;
        Interpolate(lower, lowerPoint);
        Interpolate(upper, upperPoint);
        const float lowerDifference = distanceTo(lowerPoint) - distanceSquared;
        const float upperDifference = distanceTo(upperPoint) - distanceSquared;
        const float toleranceScale = lowerDifference * upperDifference < 0.0f ? DAT_14302e828 : 0.01f;
        float parameterTolerance = inverseLength * tolerance * toleranceScale;
        if (parameterTolerance > 0.1f) {
            parameterTolerance = 0.1f;
        } else if (parameterTolerance < 0.0001f) {
            parameterTolerance = 0.0001f;
        }

        for (;;) {
            if ((pointDistanceSquared < minDistanceSquared && forward) ||
                (pointDistanceSquared > maxDistanceSquared && !forward)) {
                if (parameter >= 1.0f - parameterTolerance) {
                    found = false;
                    break;
                }
                lower = parameter;
            } else if ((pointDistanceSquared > maxDistanceSquared && forward) ||
                       (pointDistanceSquared < minDistanceSquared && !forward)) {
                if (parameter <= parameterTolerance) {
                    found = false;
                    break;
                }
                upper = parameter;
            } else {
                found = true;
                break;
            }

            const float midpoint = (upper + lower) * 0.5f;
            if (midpoint == parameter) {
                found = true;
                break;
            }
            parameter = midpoint;
            NiPoint3 sample;
            Interpolate(parameter, sample);
            point = sample;
            pointDistanceSquared = distanceTo(point);
        }

        if (found) {
            resultParameter = parameter;
            resultPoint = point;
        } else if (forward) {
            resultParameter = 1.0f;
            resultPoint = origin + displacement;
        } else {
            resultParameter = 0.0f;
            resultPoint = origin;
        }
    }
    return found;
}
}   // namespace f4m_1424a1af0
