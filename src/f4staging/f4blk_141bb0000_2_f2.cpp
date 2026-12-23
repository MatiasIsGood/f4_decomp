// src/f4staging/f4blk_141bb0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141bb2000
namespace f4m_141bb2000 {
// src: PC_PDB_2019 0x141bb2000 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, constructors, assignment and the operators used here, with their parameters)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, GetCenter, GetRadius, TestIntersect and its parameters)
class NiBound
{
public:
    const NiPoint3& GetCenter() const { return m_kCenter; }
    float GetRadius() const { return m_fRadius; }

    static bool TestIntersect(float fTime, const NiBound& kB0, const NiPoint3& kV0, const NiBound& kB1,
                              const NiPoint3& kV1);

private:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// Whether the spheres kB0 and kB1, moving at kV0 and kV1, meet within fTime. In the first sphere's frame the second
// moves at the difference of the velocities; the test takes the closest approach when it falls within fTime, the end
// of the interval when it falls after it, and the start when the spheres do not come closer at all.
bool NiBound::TestIntersect(float fTime, const NiBound& kB0, const NiPoint3& kV0, const NiBound& kB1,
                            const NiPoint3& kV1)
{
    NiPoint3 relativeVelocity = kV1 - kV0;
    float speedSquared = relativeVelocity.SqrLength();
    NiPoint3 offset = kB1.GetCenter() - kB0.GetCenter();
    float distanceSquared = offset.SqrLength();
    float radiusSum = kB0.GetRadius() + kB1.GetRadius();
    float radiusSumSquared = radiusSum * radiusSum;

    if (speedSquared > 0.0f)
    {
        float approach = offset.Dot(relativeVelocity);
        if (approach <= 0.0f)
        {
            if (-fTime * speedSquared <= approach)
            {
                return speedSquared * distanceSquared - approach * approach <= speedSquared * radiusSumSquared;
            }
            else
            {
                return fTime * (fTime * speedSquared + 2.0f * approach) + distanceSquared <= radiusSumSquared;
            }
        }
    }

    return distanceSquared <= radiusSumSquared;
}
}   // namespace f4m_141bb2000

// @f4 0x141bb2160
namespace f4m_141bb2160 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3& operator-=(const NiPoint3& p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
    NiPoint3& operator+=(const NiPoint3& p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3& operator*=(float factor) {
        x *= factor;
        y *= factor;
        z *= factor;
        return *this;
    }
    float dot(const NiPoint3& p) const { return x * p.x + y * p.y + z * p.z; }
};

struct NiBound {
    NiPoint3 center;
    float radius;
};
extern float FUN_1400269b0(NiPoint3*);

// src: REASONED from the moving-sphere intersection time, contact point and paired normals
bool FindMovingSphereContact(float maxTime, const NiBound& first, const NiPoint3& firstVelocity,
                             const NiBound& second, const NiPoint3& secondVelocity,
                             float& time, NiPoint3& point, bool wantNormals,
                             NiPoint3& firstNormal, NiPoint3& secondNormal) {
    NiPoint3 velocity = secondVelocity;
    velocity -= firstVelocity;
    float speedSquared = velocity.dot(velocity);
    NiPoint3 offset = second.center;
    offset -= first.center;
    float distanceSquared = offset.dot(offset);
    float radii = second.radius + first.radius;
    float radiusSquared = radii * radii;
    if (speedSquared > 0.0f) {
        float approach = offset.dot(velocity);
        if (approach <= 0.0f) {
            float travel = maxTime * speedSquared;
            if (-travel <= approach || maxTime * (travel + 2.0f * approach) + distanceSquared <= radiusSquared) {
                float separation = distanceSquared - radiusSquared;
                float discriminant = approach * approach - speedSquared * separation;
                if (discriminant >= 0.0f) {
                    if (separation <= 0.0f) {
                        time = 0.0f;
                        point = second.center;
                        point += first.center;
                        point *= 0.5f;
                        if (wantNormals) {
                            firstNormal = NiPoint3(offset);
                            FUN_1400269b0(&firstNormal);
                            secondNormal = firstNormal;
                            secondNormal *= -1.0f;
                        }
                    } else {
                        time = -(approach + sqrtf(discriminant)) / speedSquared;
                        if (time < 0.0f)
                            time = 0.0f;
                        else if (time > maxTime)
                            time = maxTime;
                        NiPoint3 direction = velocity;
                        direction *= time;
                        direction += offset;
                        NiPoint3 displacement = firstVelocity;
                        displacement *= time;
                        point = direction;
                        point *= first.radius / radii;
                        point += displacement;
                        point += first.center;
                        if (wantNormals) {
                            firstNormal = direction;
                            FUN_1400269b0(&firstNormal);
                            secondNormal = firstNormal;
                            secondNormal *= -1.0f;
                        }
                    }
                    return true;
                }
            }
            return false;
        }
    }
    if (distanceSquared <= radiusSquared) {
        time = 0.0f;
        point = second.center;
        point += first.center;
        point *= 0.5f;
        if (wantNormals) {
            firstNormal = offset;
            FUN_1400269b0(&firstNormal);
            secondNormal = firstNormal;
            secondNormal *= -1.0f;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141bb2160
