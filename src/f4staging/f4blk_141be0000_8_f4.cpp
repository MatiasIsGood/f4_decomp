// src/f4staging/f4blk_141be0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141be8980
namespace f4m_141be8980 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

class NiBoxBV : public NiBoundingVolume {
public:
    static bool BoxCapsuleFindIntersect(float time, const NiBoundingVolume& volume0, const NiPoint3& velocity0,
        const NiBoundingVolume& volume1, const NiPoint3& velocity1, float& contactTime, NiPoint3& contactPoint,
        bool findNormals, NiPoint3& normal0, NiPoint3& normal1);
};

class NiCapsuleBV : public NiBoundingVolume {};

class NiIntersector {
public:
    enum IntersectionType { kUnset, kDisjoint, kContact, kOverlap };

    virtual ~NiIntersector();
    virtual void Test(const NiPoint3& velocity0, const NiPoint3& velocity1);
    virtual void Find(const NiPoint3& velocity0, const NiPoint3& velocity1);
    IntersectionType GetIntersectionType() const;
    float GetContactTime() const;
    const NiPoint3& FUN_141bfbf30() const; // Contact point.
    const NiPoint3& FUN_141bfbf40() const; // Contact normal.

protected:
    virtual float Pseudodistance(const NiPoint3& velocity0, const NiPoint3& velocity1, float time) const;
    virtual void ComputeContactInformation(const NiPoint3& velocity0, const NiPoint3& velocity1);

private:
    float maxTime, timeStep, inverseTimeStep, distanceThreshold;
    int maxIterations;
    IntersectionType intersectionType;
    float contactTime;
    NiPoint3 contactPoint, contactNormal;
};

class NiBoxCapsuleIntersector : public NiIntersector {
public:
    NiBoxCapsuleIntersector(const NiBoxBV& box, const NiCapsuleBV& capsule, float time, float timeStep,
        float distanceThreshold, int maxIterations);

private:
    float Pseudodistance(const NiPoint3& velocity0, const NiPoint3& velocity1, float time) const override;
    void ComputeContactInformation(const NiPoint3& velocity0, const NiPoint3& velocity1) override;
    const NiBoxBV& box;
    const NiCapsuleBV& capsule;
    float inverseRadiusSquared;
    NiPoint3 closestPoint;
};

static_assert(sizeof(NiIntersector) == 0x40, "NiIntersector layout");
static_assert(sizeof(NiBoxCapsuleIntersector) == 0x60, "NiBoxCapsuleIntersector layout");

// src: PC_PDB_2019 0x141be8980
bool NiBoxBV::BoxCapsuleFindIntersect(float time, const NiBoundingVolume& volume0, const NiPoint3& velocity0,
    const NiBoundingVolume& volume1, const NiPoint3& velocity1, float& contactTime, NiPoint3& contactPoint,
    bool findNormals, NiPoint3& normal0, NiPoint3& normal1) {
    NiBoxCapsuleIntersector intersector(static_cast<const NiBoxBV&>(volume0), static_cast<const NiCapsuleBV&>(volume1),
        time, 0.001f, 0.0001f, 32);
    intersector.Find(velocity0, velocity1);
    contactTime = intersector.GetContactTime();
    if (intersector.GetIntersectionType() == NiIntersector::kOverlap ||
        intersector.GetIntersectionType() == NiIntersector::kContact) {
        contactPoint = intersector.FUN_141bfbf30();
        if (findNormals) {
            normal0 = intersector.FUN_141bfbf40();
            normal1 = -normal0;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141be8980
