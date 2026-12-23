// src/f4staging/f4blk_141bf0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141bfc1c0
namespace f4m_141bfc1c0 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& rhs) {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }

    NiPoint3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }

    float SquaredLength() const {
        return x * x + y * y + z * z;
    }

    void Unitize() {
        float length = sqrtf(SquaredLength());
        if (length > 1.0e-6f) {
            float inv = 1.0f / length;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};

struct NiBoundingVolume {
    virtual ~NiBoundingVolume();
};

struct NiBoxBV : NiBoundingVolume {
    NiPoint3 center;
    NiPoint3 axis[3];
    float extent[3];
};

struct NiSphereBV : NiBoundingVolume {
    NiPoint3 center;
    float radius;
};

struct NiIntersector {
    virtual ~NiIntersector();
    float maxTime;
    float timeStep;
    float inverseTimeStep;
    float tolerance;
    unsigned maxIterations;
    int intersectionType;
    float contactTime;
    NiPoint3 contactPoint;
    NiPoint3 contactNormal;
};

struct NiBoxSphereIntersector : NiIntersector {
    const NiBoxBV* box;
    const NiSphereBV* sphere;
    float inverseRadiusSquared;
    float coordinates[3];

    void ComputeContactInformation(const NiPoint3& boxVelocity, const NiPoint3& sphereVelocity);
};

void FUN_1400269b0(NiPoint3* normal);

// src: RTTI class and contact point and normal outputs
void NiBoxSphereIntersector::ComputeContactInformation(const NiPoint3& boxVelocity, const NiPoint3& sphereVelocity) {
    if (intersectionType == 2) {
        contactPoint = boxVelocity;
        contactPoint *= contactTime;
        contactPoint += box->center;
        for (int i = 0; i < 3; ++i) {
            NiPoint3 step = box->axis[i];
            step *= coordinates[i];
            contactPoint += step;
        }
        for (int i = 0; i < 3; ++i) {
            contactPoint += box->axis[i] * coordinates[i];
        }
        contactNormal = sphereVelocity;
        contactNormal *= contactTime;
        contactNormal += sphere->center;
        contactNormal -= contactPoint;
        contactNormal.Unitize();
    } else {
        float delta = sphereVelocity.SquaredLength() - boxVelocity.SquaredLength();
        if (delta < -1.0e-5f) {
            NiPoint3 direction = boxVelocity;
            direction.Unitize();
            direction *= -2.0f * sphere->radius;
            direction += box->center;
            direction -= sphere->center;
            direction.Unitize();
            contactPoint = direction;
            contactPoint *= sphere->radius;
            contactPoint += sphere->center;
            contactNormal = direction * -1.0f;
        } else {
            if (delta > 1.0e-5f) {
                contactPoint = box->center;
                for (int i = 0; i < 3; ++i) {
                    NiPoint3 step = box->axis[i];
                    step *= coordinates[i];
                    contactPoint += step;
                }
                contactPoint = box->center;
                for (int i = 0; i < 3; ++i) {
                    contactPoint += box->axis[i] * coordinates[i];
                }
            } else {
                contactPoint = sphere->center;
                contactPoint += box->center;
                contactPoint *= 0.5f;
            }
            contactNormal = sphere->center;
            contactNormal -= contactPoint;
            FUN_1400269b0(&contactNormal);
        }
    }
}
}   // namespace f4m_141bfc1c0

// @f4 0x141bfc9c0
namespace f4m_141bfc9c0 {
class NiBox {
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

class NiSqrDistance {
public:
    static float Compute(const NiPoint3& kPoint, const NiBox& kBox, float& fBoxParam0, float& fBoxParam1, float& fBoxParam2);
};

// src: PC_PDB_2019 0x141bfc9c0
float NiSqrDistance::Compute(const NiPoint3& kPoint, const NiBox& kBox, float& fBoxParam0, float& fBoxParam1, float& fBoxParam2)
{
    float dx = kPoint.x - kBox.m_kCenter.x;
    float dy = kPoint.y - kBox.m_kCenter.y;
    float dz = kPoint.z - kBox.m_kCenter.z;

    float fSqrDistance = 0.0f;
    float fDelta;
    float p0, p1, p2;

    p0 = dx * kBox.m_akAxis[0].x + dy * kBox.m_akAxis[0].y + dz * kBox.m_akAxis[0].z;
    if (p0 < -kBox.m_afExtent[0]) {
        fDelta = p0 + kBox.m_afExtent[0];
        fSqrDistance += fDelta * fDelta;
        p0 = -kBox.m_afExtent[0];
    } else if (p0 > kBox.m_afExtent[0]) {
        fDelta = p0 - kBox.m_afExtent[0];
        fSqrDistance += fDelta * fDelta;
        p0 = kBox.m_afExtent[0];
    }

    p1 = dx * kBox.m_akAxis[1].x + dy * kBox.m_akAxis[1].y + dz * kBox.m_akAxis[1].z;
    if (p1 < -kBox.m_afExtent[1]) {
        fDelta = p1 + kBox.m_afExtent[1];
        fSqrDistance += fDelta * fDelta;
        p1 = -kBox.m_afExtent[1];
    } else if (p1 > kBox.m_afExtent[1]) {
        fDelta = p1 - kBox.m_afExtent[1];
        fSqrDistance += fDelta * fDelta;
        p1 = kBox.m_afExtent[1];
    }

    p2 = dx * kBox.m_akAxis[2].x + dy * kBox.m_akAxis[2].y + dz * kBox.m_akAxis[2].z;
    if (p2 < -kBox.m_afExtent[2]) {
        fDelta = p2 + kBox.m_afExtent[2];
        fSqrDistance += fDelta * fDelta;
        p2 = -kBox.m_afExtent[2];
    } else if (p2 > kBox.m_afExtent[2]) {
        fDelta = p2 - kBox.m_afExtent[2];
        fSqrDistance += fDelta * fDelta;
        p2 = kBox.m_afExtent[2];
    }

    fBoxParam0 = p0;
    fBoxParam1 = p1;
    fBoxParam2 = p2;
    return fSqrDistance;
}
}   // namespace f4m_141bfc9c0
