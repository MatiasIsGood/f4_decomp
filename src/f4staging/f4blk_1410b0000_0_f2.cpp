// src/f4staging/f4blk_1410b0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x1410b02e0
namespace f4m_1410b02e0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3& v) const { return NiPoint3(x - v.x, y - v.y, z - v.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    float SqrLength() const { return x * x + y * y + z * z; }
};
extern const NiPoint3 DAT_145c08da0;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
    NiPoint3A operator+(const NiPoint3A& o) const {
        NiPoint3A r;
        _mm_store_ps(&r.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&o.x)));
        return r;
    }
};

namespace CombatMathUtilities {
class LineSegment {
public:
    NiPoint3 start, direction;
    float lengthSquared;
    LineSegment(const NiPoint3& from, const NiPoint3& to)
        : start(from), direction(to - from), lengthSquared(direction.SqrLength()) {}
};
void CalculateClosestPoint(const LineSegment& arSegment, const NiPoint3& arPoint, NiPoint3& arClosestPoint);
}

class BSUtilities {
public:
    static void RotateVector(NiPoint3& arVector, float afAngle, unsigned auiAxis);
};

class BGSProjectile {
public:
    char pad[0xc0];
    unsigned flags;
};

class Projectile {
public:
    virtual ~Projectile();
    BGSProjectile* GetProjectileBase() const;
    char pad08[0xc0 - 8];
    NiPoint3 angle;
    char padcc[4];
    NiPoint3A location;
    char pade0[0x18c - 0xe0];
    NiPoint3 velocity;
    char pad198[0x220 - 0x198];
    float fRange;
    float fLifetime;
};

class CombatUtilities {
public:
    static void CalculateClosestProjectileLocation(const Projectile& arProjectile, const NiPoint3& arLocation, float afTime, NiPoint3& arProjectileLocation);
};

static inline void RotateByAngles(NiPoint3& arVector, NiPoint3 aAngle) {
    arVector = NiPoint3(0.0f, 1.0f, 0.0f);
    BSUtilities::RotateVector(arVector, -aAngle.x, 0);
    BSUtilities::RotateVector(arVector, -aAngle.z, 2);
}

// src: PC_PDB_2019 0x1410b02e0
void CombatUtilities::CalculateClosestProjectileLocation(const Projectile& arProjectile, const NiPoint3& arLocation, float afTime, NiPoint3& arProjectileLocation) {
    NiPoint3 projectileVector = DAT_145c08da0;
    unsigned type = arProjectile.GetProjectileBase()->flags & 0x7f0000;
    if (type != 0x40000 && type != 0x80000) {
        float fTime = arProjectile.fLifetime < afTime ? arProjectile.fLifetime : afTime;
        projectileVector = arProjectile.velocity * -fTime;
    } else {
        RotateByAngles(projectileVector, arProjectile.angle);
        projectileVector *= arProjectile.fRange;
    }
    CombatMathUtilities::CalculateClosestPoint(CombatMathUtilities::LineSegment(arProjectile.location, arProjectile.location + projectileVector), arLocation, arProjectileLocation);
}
}   // namespace f4m_1410b02e0

// @f4 0x1410b0800
namespace f4m_1410b0800 {
class Actor {
public:
    float GetAimHeading() const;
    float GetAimLooking() const;
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

extern const float DAT_1437cd118, DAT_142c49ddc, DAT_142c49dd8;
extern float DAT_145ad87e8;

class CombatUtilities {
public:
    static NiPoint3 GetAngleToProjectedPoint(NiPoint3 aStartLocation, NiPoint3 aProjectedPoint);
    static bool IsTargetWithinFiringArc(Actor* apAttacker, const NiPoint3& arReleaseLocation, const NiPoint3& arTargetLocation, float afArcAngle, float afLookingAngle);
};

static __forceinline float NormalizeAngle(float afAngle) {
    float value = fmodf(afAngle, DAT_145ad87e8);
    if (value < 0.0f) {
        value += DAT_145ad87e8;
    }
    return value;
}

static __forceinline float AngleDifference(float afDifference) {
    if (afDifference != 0.0f) {
        if (afDifference < 0.0f) {
            if (afDifference > DAT_142c49ddc) {
                afDifference = -afDifference;
            } else {
                afDifference += DAT_1437cd118;
            }
        } else if (afDifference > DAT_142c49dd8) {
            afDifference = DAT_1437cd118 - afDifference;
        }
    }
    return fabsf(afDifference);
}

// src: PC_PDB_2019 0x1410b0800
bool CombatUtilities::IsTargetWithinFiringArc(Actor* apAttacker, const NiPoint3& arReleaseLocation, const NiPoint3& arTargetLocation, float afArcAngle, float afLookingAngle) {
    NiPoint3 rot = GetAngleToProjectedPoint(arReleaseLocation, arTargetLocation);
    if (afArcAngle < DAT_1437cd118) {
        float heading = apAttacker->GetAimHeading();
        if (AngleDifference(NormalizeAngle(rot.z) - heading) > afArcAngle * 0.5f) {
            return false;
        }
    }
    if (afLookingAngle < DAT_1437cd118) {
        float looking = apAttacker->GetAimLooking();
        if (AngleDifference(NormalizeAngle(rot.x) - looking) > afLookingAngle * 0.5f) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1410b0800
